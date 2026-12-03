struct point {
    ll x=0,y=0;
    point operator+(point p) const {return {x+p.x,y+p.y};}
    point operator-(point p) const {return {x-p.x,y-p.y};}
    point operator*(ll k) const {return {x*k,y*k};}
    bool operator==(point p) const {return x==p.x && y==p.y;}
    bool operator<(point p) const {return x!=p.x?x<p.x:y<p.y;}
    ll dot(point p) const {return x*p.x+y*p.y;}
    ll cross(point p) const {return x*p.y-y*p.x;}
    ll norm2() const {return dot(*this);}
};
