// g++ -std=c++17 -O3 search.cpp -o search
// ./search SIDE TARGET [first|list]   (2 <= SIDE <= 11)
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
using Bits = unsigned __int128;
Bits bit(int i) { return Bits(1)<<i; }
int low(Bits b) {
    return uint64_t(b) ? __builtin_ctzll(uint64_t(b)) : 64+__builtin_ctzll(uint64_t(b>>64));
}
int cap(Bits b) {return !b ? 0 : (b&(b-1)) ? 2 : 1;}
struct Search {
    int n, N, target;
    bool first, list=false;
    uint64_t nodes=0, solutions=0;
    vector<Bits> line, circle, rows, cols;
    vector<int> x,y,q,chosen,example;
    int area(int a,int b,int c) const {
        return (x[b]-x[a])*(y[c]-y[a])-(y[b]-y[a])*(x[c]-x[a]);
    }
    int det(int a,int b,int c,int d) const {
        return (q[b]-q[a])*area(a,c,d)-(q[c]-q[a])*area(a,b,d)
               +(q[d]-q[a])*area(a,b,c);
    }
    Search(int side,int t,bool stop):n(side),N(n*n),target(t),first(stop),
        line(N*N),circle(N*N*N),rows(n),cols(n),x(N),y(N),q(N) {
        for(int i=0;i<N;++i){
            x[i]=i%n; y[i]=i/n; q[i]=x[i]*x[i]+y[i]*y[i];
            rows[y[i]]|=bit(i); cols[x[i]]|=bit(i);
        }
        // Only strictly increasing indices can occur along a branch.
        for(int a=0;a<N;++a)for(int b=a+1;b<N;++b)for(int c=b+1;c<N;++c){
            if(!area(a,b,c)) line[a*N+b]|=bit(c);
            else for(int d=c+1;d<N;++d)
                if(!det(a,b,c,d)) circle[(a*N+b)*N+c]|=bit(d);
        }
    }
    Bits add(int p,Bits free) const {
        for(int i=0;i<int(chosen.size());++i){
            int a=chosen[i];
            free &= ~line[a*N+p];
            for(int j=0;j<i;++j)
                free &= ~circle[(chosen[j]*N+a)*N+p];
        }
        return free;
    }
    void visit(int row,int need,Bits free,Bits once,Bits twice){
        ++nodes;
        if(!need) {
            if(!solutions++) example=chosen;
            if(list) {
                for(int p:chosen) cout<<x[p]<<':'<<y[p]<<' ';
                cout<<'\n';
            }
            return;
        }
        if(2*(n-row)<need) return;
        int available=0;
        for(int i=row;i<n;++i) available+=cap(rows[i]&free);
        if(available<need) return;
        int colbound=0;
        for(int i=0;i<n;++i) if(!(twice&bit(i)))
            colbound += (once&bit(i)) ? int(bool(cols[i]&free)) : cap(cols[i]&free);
        if(colbound<need) return;
        Bits options=free&rows[row], later=free&~rows[row];
        for(Bits u=options;u;u&=u-1) {
            int a=low(u);
            Bits ax=bit(x[a]), after=add(a,later|(u&(u-1)));
            chosen.push_back(a);
            if(need>=2) for(Bits v=after&options;v;v&=v-1){
                int b=low(v);
                Bits bx=bit(x[b]), next=add(b,after&later);
                chosen.push_back(b);
                visit(row+1,need-2,next,once|ax|bx,twice|(once&(ax|bx)));
                chosen.pop_back();
                if(first && solutions) return;
            }
            if(need-1<=2*(n-row-1))
                visit(row+1,need-1,after&later,once|ax,twice|(once&ax));
            chosen.pop_back();
            if(first && solutions) return;
        }
        if(need<=2*(n-row-1)) visit(row+1,need,later,once,twice);
    }
    void run(){
        visit(0,target,bit(N)-1,0,0);
        if(list) return;
        cout<<n<<" "<<target<<" "<<(first?"first":"all")<<" "<<solutions<<" "<<nodes;
        for(int p:example)cout<<" "<<x[p]<<":"<<y[p];
        cout<<endl;
    }
};
int main(int argc,char** argv){
    if(argc!=3 && argc!=4)return 1;
    int n=stoi(argv[1]),t=stoi(argv[2]);
    if(n<2||n>11||t<1||t>2*n||(argc==4&&string(argv[3])!="first"&&string(argv[3])!="list"))return 1;
    Search s(n,t,argc==4 && string(argv[3])=="first");
    s.list=(argc==4 && string(argv[3])=="list");
    s.run();
}
