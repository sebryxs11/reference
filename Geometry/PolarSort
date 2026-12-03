void polar_sort(vector<point>& v,point p){
    sort(all(v),[&](point a,point b){
        ll x=a.x-p.x,y=a.y-p.y;
        ll X=b.x-p.x,Y=b.y-p.y;

        bool h=y<0 || (y==0 && x<0);
        bool H=Y<0 || (Y==0 && X<0);

        if(h!=H) return h<H;

        ll c=x*Y-y*X;
        if(c) return c>0;

        return x*x+y*y<X*X+Y*Y;
    });
}
