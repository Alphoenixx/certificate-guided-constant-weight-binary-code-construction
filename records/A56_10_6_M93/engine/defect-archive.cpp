#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cmath>
#include <csignal>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <mutex>
#include <numeric>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_set>
#include <vector>
namespace fs=std::filesystem; using Mask=uint64_t; using Clock=std::chrono::steady_clock;
struct P{int n=49,w=5,d=8,M=105,threads=8,samples=384,restart=24000,progress=3,archiveCap=128;uint64_t seed=1;double hours=.1;fs::path seedCode,out="runs/defect_archive";};
struct Entry{int obj;uint64_t h;std::vector<Mask> c;};
static std::atomic<bool> stopFlag{false},found{false};static std::atomic<int> repairActive{0};static std::atomic<uint64_t> iterations{0},moves{0},restarts{0},repairs{0},repairNodes{0},repairStates{0},repairSkipped{0},coversTried{0},archiveReplacements{0},equalStateOffers{0},stateDumps{0};static std::atomic<int> globalBest{1<<30};static std::mutex mu,repairMemoMu;static std::vector<Entry> archive;static std::unordered_set<uint64_t> repairedStates;
static int pc(Mask x){return std::popcount(x);}static int inter(Mask a,Mask b){return pc(a&b);}static uint64_t mix64(uint64_t x){x^=x>>30;x*=0xbf58476d1ce4e5b9ULL;x^=x>>27;x*=0x94d049bb133111ebULL;return x^(x>>31);}static int pid(int a,int b,int n){if(a>b)std::swap(a,b);return a*n+b;}
static std::string bits(Mask x,int n){std::string s;for(int i=0;i<n;i++)s+=((x>>i)&1)?'1':'0';return s;}
static int listPairs(Mask x,int n,std::array<int,28>&q){std::array<int,8>a{};int k=0;for(Mask z=x;z;z&=z-1)a[k++]=std::countr_zero(z);int m=0;for(int i=0;i<k;i++)for(int j=i+1;j<k;j++)q[m++]=pid(a[i],a[j],n);return m;}
static std::vector<Mask> load(const P&p){std::ifstream f(p.seedCode);if(!f)throw std::runtime_error("cannot open seed");std::vector<Mask>c;std::string s;while(std::getline(f,s)){if(s.empty()||s[0]=='#')continue;while(!s.empty()&&(s.back()=='\r'||s.back()==' '))s.pop_back();if((int)s.size()!=p.n)throw std::runtime_error("bad row length");Mask x=0;for(int i=0;i<p.n;i++){if(s[i]=='1')x|=Mask(1)<<i;else if(s[i]!='0')throw std::runtime_error("bad character");}if(pc(x)!=p.w)throw std::runtime_error("bad weight");c.push_back(x);}if((int)c.size()!=p.M)throw std::runtime_error("bad seed size");return c;}
static bool valid(const std::vector<Mask>&c,const P&p){if((int)c.size()!=p.M+1)return false;std::unordered_set<Mask>s;for(Mask x:c)if(pc(x)!=p.w||!s.insert(x).second)return false;for(size_t i=0;i<c.size();i++)for(size_t j=0;j<i;j++)if(inter(c[i],c[j])>1)return false;return true;}
static int objective(const std::vector<Mask>&c,const P&p,std::vector<uint8_t>*out=nullptr){std::vector<uint8_t>cnt((size_t)p.n*p.n);std::array<int,28>q{};for(Mask x:c){int m=listPairs(x,p.n,q);for(int i=0;i<m;i++)cnt[q[i]]++;}int o=0;for(int z:cnt)o+=z*(z-1)/2;if(out)*out=std::move(cnt);return o;}
static int blockConf(Mask x,const P&p,const std::vector<uint8_t>&cnt){std::array<int,28>q{};int m=listPairs(x,p.n,q),v=0;for(int i=0;i<m;i++)v+=std::max(0,(int)cnt[q[i]]-1);return v;}
static uint64_t codeHash(const std::vector<Mask>&c){uint64_t h=0;for(Mask x:c)h^=mix64(x+0x9e3779b97f4a7c15ULL);return h;}
static void writeCode(const fs::path&p,const P&cfg,const std::vector<Mask>&c,const std::string&tag){fs::create_directories(p.parent_path());std::ofstream f(p);f<<"# "<<tag<<"\n";for(Mask x:c)f<<bits(x,cfg.n)<<"\n";}
static void offer(const P&p,const std::vector<Mask>&c,int obj){
 int old=globalBest.load();while(obj<old&&!globalBest.compare_exchange_weak(old,obj)){}uint64_t h=codeHash(c);
 {std::lock_guard l(mu);bool seen=false;for(auto&e:archive)if(e.h==h){seen=true;break;}
  if(!seen&&(obj<=globalBest.load()+2||archive.empty())){
   Entry ne{obj,h,c};
   if((int)archive.size()<p.archiveCap)archive.push_back(std::move(ne));
   else{
    int worst=archive.back().obj;
    if(obj<=worst){size_t lo=0;while(lo<archive.size()&&archive[lo].obj<obj)lo++;size_t span=archive.size()-lo;size_t at=span?lo+(h%span):archive.size()-1;archive[at]=std::move(ne);archiveReplacements++;}
   }
   std::sort(archive.begin(),archive.end(),[](auto&a,auto&b){return a.obj<b.obj||(a.obj==b.obj&&a.h<b.h);});
  }
  if(obj==1&&!seen){uint64_t k=stateDumps++;if(k<1200)writeCode(p.out/"archive_obj1"/("state_"+std::to_string(k)+".blocks"),p,c,"objective-one archive state");}
  if(obj<old)writeCode(p.out/"BEST_CONFLICT.blocks",p,c,"best conflict objective="+std::to_string(obj));
 }
 if(obj==0&&valid(c,p)&&!found.exchange(true)){std::lock_guard l(mu);writeCode(p.out/"FOUND.blocks",p,c,"VALID M+1");stopFlag=true;}
}
static Mask randomMask(const P&p,std::mt19937_64&r){Mask x=0;while(pc(x)<p.w)x|=Mask(1)<<(r()%p.n);return x;}
static Mask biasedMask(const P&p,std::mt19937_64&r,const std::vector<uint8_t>&cnt,const std::vector<int>&deg){std::array<int,8>a{};int k=0,ideal=(p.M+1)*p.w/p.n;while(k<p.w){int bv=-1,bc=1<<30;for(int t=0;t<40;t++){int v=r()%p.n;bool used=false;for(int j=0;j<k;j++)used|=a[j]==v;if(used)continue;int cost=std::max(0,deg[v]-ideal)*5+(r()%24);for(int j=0;j<k;j++)cost+=160*cnt[pid(v,a[j],p.n)];if(cost<bc){bc=cost;bv=v;}}if(bv<0)for(int v=0;v<p.n;v++){bool u=false;for(int j=0;j<k;j++)u|=a[j]==v;if(!u){bv=v;break;}}a[k++]=bv;}Mask x=0;for(int i=0;i<k;i++)x|=Mask(1)<<a[i];return x;}
static void leaveRemove(Mask x,std::array<Mask,62>&g){std::array<int,8>a{};int k=0;for(Mask z=x;z;z&=z-1)a[k++]=std::countr_zero(z);for(int i=0;i<k;i++)for(int j=i+1;j<k;j++){g[a[i]]&=~(Mask(1)<<a[j]);g[a[j]]&=~(Mask(1)<<a[i]);}}
static void enumerate(const P&p,const std::array<Mask,62>&g,Mask common,int need,Mask chosen,std::vector<Mask>&out,size_t cap){if(out.size()>=cap)return;if(!need){out.push_back(chosen);return;}if(pc(common)<need)return;while(common&&out.size()<cap){int v=std::countr_zero(common);common&=common-1;if(pc(common)<need-1&&need>1)break;enumerate(p,g,common&g[v],need-1,chosen|(Mask(1)<<v),out,cap);}}
struct Solver{const std::vector<Mask>&c;uint64_t nodes=0,limit;std::mt19937_64&r;
 bool dfs(std::vector<int>a,int need,std::vector<Mask>&pick){
  if(!need)return true;if(a.size()<(size_t)need||nodes>=limit)return false;
  if(a.size()>24){std::vector<std::pair<int,int>>rank;rank.reserve(a.size());for(int x:a){int d=0;for(int t=0;t<48&&t<(int)a.size();t++){int y=a[(t*37+r()%a.size())%a.size()];d+=x!=y&&inter(c[x],c[y])<=1;}rank.push_back({-d,x});}std::sort(rank.begin(),rank.end());for(size_t i=0;i<a.size();i++)a[i]=rank[i].second;}
  for(size_t i=0;i+(size_t)need<=a.size();i++){if(++nodes>limit)return false;int x=a[i];std::vector<int>n;n.reserve(a.size()-i-1);for(size_t j=i+1;j<a.size();j++)if(inter(c[x],c[a[j]])<=1)n.push_back(a[j]);pick.push_back(c[x]);if(dfs(std::move(n),need-1,pick))return true;pick.pop_back();}
  return false;
 }
 bool solve(int need,std::vector<Mask>&pick){std::vector<int>a(c.size());std::iota(a.begin(),a.end(),0);std::shuffle(a.begin(),a.end(),r);return dfs(std::move(a),need,pick);}
};
static void enumerateRandom(const P&p,const std::array<Mask,62>&g,Mask common,int need,Mask chosen,std::vector<Mask>&out,size_t cap,std::mt19937_64&r){
 if(out.size()>=cap)return;if(!need){out.push_back(chosen);return;}if(pc(common)<need)return;
 std::array<int,62>v{};int k=0;for(Mask z=common;z;z&=z-1)v[k++]=std::countr_zero(z);std::shuffle(v.begin(),v.begin()+k,r);
 for(int ii=0;ii<k&&out.size()<cap;ii++){int x=v[ii];Mask later=0;for(int jj=ii+1;jj<k;jj++)later|=Mask(1)<<v[jj];if(pc(later)<need-1&&need>1)continue;enumerateRandom(p,g,later&g[x],need-1,chosen|(Mask(1)<<x),out,cap,r);}
}
static bool coverHits(const std::vector<int>&v,int x){return std::find(v.begin(),v.end(),x)!=v.end();}
static void genCovers(const std::vector<std::pair<int,int>>&edges,std::vector<int>&chosen,std::vector<std::vector<int>>&out,int cap){
 if((int)chosen.size()>cap)return;int ei=-1;for(size_t i=0;i<edges.size();i++)if(!coverHits(chosen,edges[i].first)&&!coverHits(chosen,edges[i].second)){ei=(int)i;break;}
 if(ei<0){auto z=chosen;std::sort(z.begin(),z.end());out.push_back(std::move(z));return;}
 for(int x:{edges[ei].first,edges[ei].second}){chosen.push_back(x);genCovers(edges,chosen,out,cap);chosen.pop_back();}
}
static bool solveSmall(const std::vector<Mask>&cand,int need,std::vector<Mask>&pick,std::mt19937_64&r,uint64_t limit,uint64_t&nodes){
 if(need==0)return true;if((int)cand.size()<need)return false;if(need==1){pick.push_back(cand[r()%cand.size()]);return true;}
 if(need==2){size_t N=cand.size();for(int t=0;t<200000;t++){size_t a=r()%N,b=r()%N;if(a!=b&&inter(cand[a],cand[b])<=1){pick={cand[a],cand[b]};nodes+=t+1;return true;}}}
 Solver sol{cand,0,limit,r};bool ok=sol.solve(need,pick);nodes+=sol.nodes;return ok;
}
static void exactRepair(const P&p,const std::vector<Mask>&c,const std::vector<uint8_t>&cnt,std::mt19937_64&r){
 if(globalBest.load()>4)return;int slots=std::max(1,p.threads/2);int was=repairActive.fetch_add(1);if(was>=slots){repairActive.fetch_sub(1);repairSkipped++;return;}struct U{~U(){repairActive.fetch_sub(1);}}u;
 uint64_t hh=codeHash(c);{std::lock_guard l(repairMemoMu);if(!repairedStates.insert(hh).second)return;}repairStates++;uint64_t serial=repairs++;bool deep=(serial%2)==0;
 std::vector<std::pair<int,int>>edges;Mask badUnion=0;for(size_t i=0;i<c.size();i++)for(size_t j=0;j<i;j++)if(inter(c[i],c[j])>1){edges.push_back({(int)j,(int)i});badUnion|=c[i]|c[j];}
 if(edges.empty()||edges.size()>12)return;
 std::vector<std::vector<int>>covers;std::vector<int>chosen;genCovers(edges,chosen,covers,8);std::sort(covers.begin(),covers.end());covers.erase(std::unique(covers.begin(),covers.end()),covers.end());
 std::sort(covers.begin(),covers.end(),[](auto&a,auto&b){return a.size()<b.size();});if(covers.size()>32)covers.resize(32);
 for(auto cover:covers){
  std::vector<std::pair<int,int>>ranked;for(size_t i=0;i<c.size();i++)if(!coverHits(cover,(int)i)){int ov=pc(c[i]&badUnion),unlock=0;std::array<int,28>q{};int m=listPairs(c[i],p.n,q);for(int j=0;j<m;j++)unlock+=cnt[q[j]]==1;ranked.push_back({-(ov*128+unlock),(int)i});}std::sort(ranked.begin(),ranked.end());
  for(int extra=0;extra<=(deep?10:5)&&!stopFlag;extra++)for(int at=0;at<(extra?(deep?16:10):2)&&!stopFlag;at++){
   coversTried++;std::vector<int>del=cover,pool;std::vector<char>gone(c.size());for(int i:cover)gone[i]=1;
   if(at<8){int off=at;for(auto [sc,i]:ranked)if((int)pool.size()<extra+off)pool.push_back(i);if(off&&pool.size()>(size_t)extra)pool.erase(pool.begin(),pool.begin()+std::min<int>(off,pool.size()-extra));}
   else{for(size_t i=0;i<c.size();i++)if(!gone[i])pool.push_back(i);std::shuffle(pool.begin(),pool.end(),r);}
   for(int i=0;i<extra&&i<(int)pool.size();i++){del.push_back(pool[i]);gone[pool[i]]=1;}
   std::vector<Mask>base;for(size_t i=0;i<c.size();i++)if(!gone[i])base.push_back(c[i]);
   std::array<Mask,62>g{};Mask all=(Mask(1)<<p.n)-1;for(int i=0;i<p.n;i++)g[i]=all&~(Mask(1)<<i);for(Mask x:base)leaveRemove(x,g);
   std::vector<Mask>cand;size_t cap=del.size()==1?512:(del.size()==2?24000:(del.size()==3?90000:(deep?250000:120000)));enumerateRandom(p,g,all,p.w,0,cand,cap,r);std::unordered_set<Mask>pres(base.begin(),base.end());cand.erase(std::remove_if(cand.begin(),cand.end(),[&](Mask x){return pres.count(x);}),cand.end());std::shuffle(cand.begin(),cand.end(),r);
   std::vector<Mask>pick;uint64_t nodes=0,lim=del.size()<=2?(deep?6000000:1000000):(deep?600000:200000);if(solveSmall(cand,(int)del.size(),pick,r,lim,nodes)){auto win=base;win.insert(win.end(),pick.begin(),pick.end());if(valid(win,p)){repairNodes+=nodes;offer(p,win,0);return;}}repairNodes+=nodes;
  }
 }
}
static std::vector<Mask> initial(const P&p,const std::vector<Mask>&seed,std::mt19937_64&r){std::vector<Mask>c;{std::lock_guard l(mu);if(!archive.empty()&&(r()%3)==0)c=archive[r()%archive.size()].c;}if(!c.empty())return c;c=seed;std::vector<uint8_t>cnt;objective(c,p,&cnt);std::vector<int>deg(p.n);for(Mask x:c)for(Mask z=x;z;z&=z-1)deg[std::countr_zero(z)]++;std::unordered_set<Mask>pres(c.begin(),c.end());Mask best=0;int bc=1<<30;for(int t=0;t<6000;t++){Mask x=biasedMask(p,r,cnt,deg);if(pres.count(x))continue;std::array<int,28>q{};int m=listPairs(x,p.n,q),v=0;for(int i=0;i<m;i++)v+=cnt[q[i]];if(v<bc){bc=v;best=x;if(!v)break;}}if(!best)best=randomMask(p,r);c.push_back(best);return c;}
static void worker(P p,int id,const std::vector<Mask>&seed){std::mt19937_64 r(p.seed^mix64(id+1));while(!stopFlag){auto c=initial(p,seed,r);std::unordered_set<Mask>pres(c.begin(),c.end());std::vector<uint8_t>cnt;int obj=objective(c,p,&cnt);std::vector<int>deg(p.n);for(Mask x:c)for(Mask z=x;z;z&=z-1)deg[std::countr_zero(z)]++;offer(p,c,obj);if(obj<=4)exactRepair(p,c,cnt,r);double temp=2.5;uint64_t stale=0;for(int it=0;it<p.restart&&!stopFlag;it++){iterations++;stale++;int victim=-1,vc=-1;for(int t=0;t<56;t++){int i=r()%c.size(),z=blockConf(c[i],p,cnt);if(z>vc){vc=z;victim=i;}}if(victim<0)break;Mask old=c[victim];std::array<int,28>oq{};int om=listPairs(old,p.n,oq),baseObj=obj;auto base=cnt;for(int i=0;i<om;i++){baseObj-=base[oq[i]]-1;base[oq[i]]--;}auto bd=deg;for(Mask z=old;z;z&=z-1)bd[std::countr_zero(z)]--;Mask choice=0;int co=1<<30,ce=1<<30;int ns=p.samples+std::min<int>(p.samples,stale/800);for(int s=0;s<ns;s++){Mask x=(s%13==0)?randomMask(p,r):biasedMask(p,r,base,bd);if(x==old||pres.count(x))continue;std::array<int,28>q{};int m=listPairs(x,p.n,q),no=baseObj;for(int i=0;i<m;i++)no+=base[q[i]];int pen=0;for(Mask z=x;z;z&=z-1){int v=std::countr_zero(z);int d=bd[v]+1,ideal=(p.M+1)*p.w/p.n;pen+=(d-ideal)*(d-ideal);}int e=no*1024+pen;if(e<ce){ce=e;co=no;choice=x;}}if(!choice)continue;int cur=obj*1024,delta=ce-cur;bool take=delta<=0||std::generate_canonical<double,53>(r)<std::exp(-delta/(1024.0*std::max(.05,temp)));if(!take){temp=std::min(6.0,temp*1.001);continue;}pres.erase(old);pres.insert(choice);c[victim]=choice;cnt=std::move(base);std::array<int,28>q{};int m=listPairs(choice,p.n,q);for(int i=0;i<m;i++)cnt[q[i]]++;deg=std::move(bd);for(Mask z=choice;z;z&=z-1)deg[std::countr_zero(z)]++;int prev=obj;obj=co;moves++;temp=std::max(.08,temp*.9994);if(obj<prev){stale=0;offer(p,c,obj);if(obj<=4)exactRepair(p,c,cnt,r);}else if(obj<=4&&((moves.load()&63)==0)){equalStateOffers++;offer(p,c,obj);exactRepair(p,c,cnt,r);}if(stale>5000&&stale%1000==0)temp=std::min(6.0,temp*1.7);}restarts++;}}
static P parse(int ac,char**av){P p;for(int i=1;i<ac;i++){std::string a=av[i];auto v=[&](){if(++i>=ac)throw std::runtime_error("missing "+a);return std::string(av[i]);};if(a=="--n")p.n=std::stoi(v());else if(a=="--w")p.w=std::stoi(v());else if(a=="--d")p.d=std::stoi(v());else if(a=="--size")p.M=std::stoi(v());else if(a=="--threads")p.threads=std::stoi(v());else if(a=="--hours")p.hours=std::stod(v());else if(a=="--seed")p.seed=std::stoull(v());else if(a=="--seed-code")p.seedCode=v();else if(a=="--samples")p.samples=std::stoi(v());else if(a=="--restart")p.restart=std::stoi(v());else if(a=="--progress-sec")p.progress=std::stoi(v());else if(a=="--archive-cap")p.archiveCap=std::stoi(v());else if(a=="--out")p.out=v();else throw std::runtime_error("unknown "+a);}if(p.n>62||p.w>8||p.d!=2*(p.w-1)||p.seedCode.empty())throw std::runtime_error("invalid parameters");return p;}
static void sig(int){stopFlag=true;}int main(int ac,char**av){try{P p=parse(ac,av);auto seed=load(p);fs::create_directories(p.out);std::signal(SIGINT,sig);std::signal(SIGTERM,sig);auto st=Clock::now(),end=st+std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(p.hours*3600));std::vector<std::thread>ts;for(int i=0;i<p.threads;i++)ts.emplace_back(worker,p,i,std::cref(seed));auto next=st+std::chrono::seconds(p.progress);while(!stopFlag&&Clock::now()<end){std::this_thread::sleep_for(std::chrono::milliseconds(50));if(Clock::now()>=next){double sec=std::chrono::duration<double>(Clock::now()-st).count();std::cout<<"["<<(int)sec<<"s] iter="<<iterations<<" ips="<<(uint64_t)(iterations.load()/std::max(.001,sec))<<" moves="<<moves<<" restarts="<<restarts<<" archive="<<archive.size()<<" archive_repl="<<archiveReplacements<<" repair_states="<<repairStates<<" repair_skipped="<<repairSkipped<<" repairs="<<repairs<<" covers="<<coversTried<<" repair_nodes="<<repairNodes<<" state_dumps="<<stateDumps<<" equal_offers="<<equalStateOffers<<" repair_active="<<repairActive<<" best="<<globalBest<<"\n"<<std::flush;next=Clock::now()+std::chrono::seconds(p.progress);}}stopFlag=true;for(auto&t:ts)t.join();std::cout<<"Stopped best="<<globalBest<<" found="<<found<<"\n";return found?0:1;}catch(std::exception&e){std::cerr<<e.what()<<"\n";return 2;}}
