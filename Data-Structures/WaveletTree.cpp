struct WT {
    int B;
    vector<ll> xs;
    vector<int> z;
    vector<vector<int>> p;
 
    WT() {}
    WT(const vector<ll>& a):xs(a){
        sort(all(xs));
        xs.erase(unique(all(xs)),xs.end());
        int n=sz(a);
        B=0;
        while((1LL<<B)<sz(xs)) B++;
 
        z.resize(B);
        p.assign(B,vector<int>(n+1));
        vector<int> u(n),v(n);
 
        rep(i,0,n) u[i]=lower_bound(all(xs),a[i])-xs.begin();
 
        for(int b=B-1;b>=0;b--){
            auto &P=p[b];
            rep(i,0,n) P[i+1]=P[i]+((u[i]>>b)&1);
            int x=0,y=z[b]=n-P[n];
            for(int t:u) ((t>>b)&1?v[y++]:v[x++])=t;
            u.swap(v);
        }
    }
 
    int rklt(int l,int r,int k) const {
        if(k<=0) return 0;
        if(k>=sz(xs)) return r-l;
        int ans=0;
        for(int b=B-1;b>=0;b--){
            int L=p[b][l],R=p[b][r];
            if((k>>b)&1){
                ans+=r-l-R+L;
                l=z[b]+L; r=z[b]+R;
            }else l-=L,r-=R;
        }
        return ans;
    }
 
    ll kth(int l,int r,int k) const {
        int v=0;
        for(int b=B-1;b>=0;b--){
            int L=p[b][l],R=p[b][r],q=r-l-R+L;
            if(k<q) l-=L,r-=R;
            else{
                k-=q; v|=1<<b;
                l=z[b]+L; r=z[b]+R;
            }
        }
        return xs[v];
    }
 
    int lt(int l,int r,ll x) const {
        return rklt(l,r,lower_bound(all(xs),x)-xs.begin());
    }
};
