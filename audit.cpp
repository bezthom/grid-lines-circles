// Independent decision/counting search. Group whole lines and circles, then
// maintain occupancy counts as points are inserted and removed.
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
struct Shape {
    int limit, filled;
    vector<int> sites;
};
struct Audit {
    int n,N;
    vector<Shape> shapes;
    vector<vector<int>> incident;
    vector<int> blocked;
    uint64_t count=0;
    Audit(int side): n(side),N(n*n),incident(N),blocked(N) {
        // Column-major indexing. A line has equation A*x+B*y=C.
        // For each perpendicular bisector, (A,B) is twice the difference.
        auto bisector=[&](int i,int j) {
            int x=i/n,y=i%n,u=j/n,v=j%n;
            return array<int,3>{2*(u-x),2*(v-y),u*u+v*v-x*x-y*y};
        };
        auto store=[&](int limit,vector<int> list){
            if(int(list.size())<=limit) return;
            for(int i:list) incident[i].push_back(shapes.size());
            shapes.push_back({limit,0,move(list)});
        };
        for(int i=0;i<N;++i) for(int j=i+1;j<N;++j) {
            auto [a,b,c]=bisector(i,j);
            vector<int> list;
            for(int p=0;p<N;++p)
                if(b*(p/n-i/n)==a*(p%n-i%n)) list.push_back(p);
            if(list[0]==i && list[1]==j) store(2,move(list));
            for(int k=j+1;k<N;++k) {
                auto [d,e,f]=bisector(i,k);
                // (X/W,Y/W) is the circumcenter by Cramer's rule.
                long long W=a*e-b*d,X=c*e-b*f,Y=a*f-c*d;
                if(!W) continue;
                auto dist=[&](int p){
                    long long dx=W*(p/n)-X,dy=W*(p%n)-Y;
                    return dx*dx+dy*dy;
                };
                auto r=dist(i);
                vector<int> on;
                for(int p=0;p<N;++p) if(dist(p)==r) on.push_back(p);
                if(on[0]==i && on[1]==j && on[2]==k) store(3,move(on));
            }
        }
    }
    void change(int p,int sign) {
        for(int index:incident[p]){
            auto &s=shapes[index];
            if(sign>0) ++s.filled;
            if(s.filled==s.limit)
                for(int q:s.sites) blocked[q]+=sign;
            if(sign<0) --s.filled;
        }
    }
    void solve(int pending,int want) {
        if(want==0) {++count;return;}
        int col=-1,fewest=n+1,bound=0;
        for(int x=0;x<n;++x) if(pending&(1<<x)) {
            int open=0;
            for(int p=x*n;p<(x+1)*n;++p) open+=(blocked[p]==0);
            bound+=min(2,open);
            if(open<fewest) { fewest=open;col=x; }
        }
        if(bound<want)return;
        int rest=pending^(1<<col);
        int start=col*n,end=start+n;
        int deficit=2*__builtin_popcount(pending)-want;
        if(deficit>=2) solve(rest,want);
        for(int p=start;p<end;++p) if(!blocked[p]){
            change(p,1);
            if(deficit>=1) solve(rest,want-1);
            if(want>=2) for(int q=p+1;q<end;++q) if(!blocked[q]){
                change(q,1);
                solve(rest,want-2);
                change(q,-1);
            }
            change(p,-1);
        }
    }
};
int main(int argc,char** argv){
    if(argc!=3)return 1;
    int n=stoi(argv[1]),goal=stoi(argv[2]);
    if(n<2||n>11||goal<1||goal>2*n)return 1;
    Audit a(n);
    a.solve((1<<n)-1,goal);
    cout<<n<<" "<<goal<<" "<<a.count<<endl;
}
