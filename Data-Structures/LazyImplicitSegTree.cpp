const ll LIM = 2e9 + 67;

struct ST {
    static constexpr ll ID=-1,E=0; // ID identidad del lazy, E identidad de la query

    ll op(ll a,ll b) const {return max(a,b);} // combinar segmentos
    ll ini(ll n) const {return 0;} // valor iniciar de segmento
    ll app(ll a,ll x,ll n) const {return x==ID?a:x;} // update de x a nodo de valor a
    ll comp(ll a,ll b) const {return b==ID?a:b;} // lazy a al aplicar nuevo lazy b

    struct N {ll v=0,z=ID; int L=0,R=0;};
    vector<N> t{{}};
    int rt=0;

    ll get(int u,ll n) const {
        return u?t[u].v:ini(n);
    }

    int mk(int u,ll n){
        if(!u) u=sz(t),t.pb({ini(n),ID,0,0});
        return u;
    }

    int put(int u,ll n,ll x){
        if(x==ID) return u;
        u=mk(u,n);
        t[u].v=app(t[u].v,x,n);
        t[u].z=comp(t[u].z,x);
        return u;
    }

    int upd(int u,ll l,ll r,ll a,ll b,ll x){
        if(a==l && b==r) return put(u,r-l,x);
        u=mk(u,r-l);
        ll m=mid,z=t[u].z;

        if(z!=ID){
            t[u].L=put(t[u].L,m-l,z);
            t[u].R=put(t[u].R,r-m,z);
            t[u].z=ID;
        }

        if(a<m) t[u].L=upd(t[u].L,l,m,a,min(b,m),x);
        if(m<b) t[u].R=upd(t[u].R,m,r,max(a,m),b,x);
        t[u].v=op(get(t[u].L,m-l),get(t[u].R,r-m));
        return u;
    }

    ll qry(int u,ll l,ll r,ll a,ll b,ll z) const {
        if(!u) return app(ini(b-a),z,b-a);
        if(a==l && b==r) return app(t[u].v,z,r-l);
        ll m=mid;
        z=comp(t[u].z,z);

        if(b<=m) return qry(t[u].L,l,m,a,b,z);
        if(a>=m) return qry(t[u].R,m,r,a,b,z);
        return op(qry(t[u].L,l,m,a,m,z),
                  qry(t[u].R,m,r,m,b,z));
    }

    void upd(ll a,ll b,ll x){
        if(a<b && x!=ID) rt=upd(rt,-LIM,LIM+1,a,b,x);
    }

    ll qry(ll a,ll b) const {
        return a<b?qry(rt,-LIM,LIM+1,a,b,ID):E;
    }
};
