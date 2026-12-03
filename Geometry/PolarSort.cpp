/*
Ordena los puntos del vector "v" usando como pivote el punto p
*/

#include "Point.cpp"

int half(point a){
    return a.y<0 || (a.y==0 && a.x<0);
}

void polar_sort(vector<point>& v,point p){
    sort(all(v),[&](point a,point b){
        a=a-p; b=b-p;
        if(half(a)!=half(b)) return half(a)<half(b);
        ll c=a.cross(b);
        if(c) return c>0;
        return a.norm2()<b.norm2();
    });
}
