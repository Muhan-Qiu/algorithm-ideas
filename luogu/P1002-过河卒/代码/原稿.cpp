// 原稿：按公式直接写成四层枚举
// 洛谷 P1002 过河卒
#include <iostream>
using namespace std;

int bx, by, cx, cy;
int m, n;

int p[9][2];

int factorial(int a){
    if(a == 0) return 1;
    return a * factorial(a-1);
}

long long full_condition(int m,int n){
    long long ans=1;
    for(int i=1;i<=m;i++){
        ans=ans*(n+i)/i;
    }
    return ans;
}

// 经过一个点的情况
long long repeat1(int cx,int cy){
    return full_condition(cx,cy)
         * full_condition(n-cx,m-cy);
}

// 两个点都出现的情况
long long repeat2(int ex,int ey,int fx,int fy){
    if(ex>fx || ey>fy) return 0;

    return full_condition(ex,ey)
         * full_condition(fx-ex,fy-ey)
         * full_condition(n-fx,m-fy);
}

// 三个点都出现的情况
long long repeat3(int gx,int gy,int hx,int hy,int ix,int iy){
    if(gx>hx || gy>hy) return 0;
    if(hx>ix || hy>iy) return 0;

    return full_condition(gx,gy)
         * full_condition(hx-gx,hy-gy)
         * full_condition(ix-hx,iy-hy)
         * full_condition(n-ix,m-iy);
}

// 四个点都出现的情况
long long repeat4(int ax,int ay,int bx,int by,
                  int cx,int cy,int dx,int dy){
    if(ax>bx || ay>by) return 0;
    if(bx>cx || by>cy) return 0;
    if(cx>dx || cy>dy) return 0;

    return full_condition(ax,ay)
         * full_condition(bx-ax,by-ay)
         * full_condition(cx-bx,cy-by)
         * full_condition(dx-cx,dy-cy)
         * full_condition(n-dx,m-dy);
}

// 一个点：减
void num_1(long long &ans){
    for(int i=0;i<9;i++){
        if(p[i][0]<0 || p[i][0]>n ||
           p[i][1]<0 || p[i][1]>m) continue;

        ans-=repeat1(p[i][0],p[i][1]);
    }
}

// 两个点：加
void num_2(long long &ans){
    for(int i=0;i<9;i++){
        if(p[i][0]<0 || p[i][0]>n ||
           p[i][1]<0 || p[i][1]>m) continue;

        for(int j=0;j<9;j++){
            if(i==j) continue;
            if(p[j][0]<0 || p[j][0]>n ||
               p[j][1]<0 || p[j][1]>m) continue;

            ans+=repeat2(p[i][0],p[i][1],
                         p[j][0],p[j][1]);
        }
    }
}

// 三个点：减
void num_3(long long &ans){
    for(int i=0;i<9;i++){
        if(p[i][0]<0 || p[i][0]>n ||
           p[i][1]<0 || p[i][1]>m) continue;

        for(int j=0;j<9;j++){
            if(i==j) continue;
            if(p[j][0]<0 || p[j][0]>n ||
               p[j][1]<0 || p[j][1]>m) continue;

            for(int k=0;k<9;k++){
                if(i==k || j==k) continue;
                if(p[k][0]<0 || p[k][0]>n ||
                   p[k][1]<0 || p[k][1]>m) continue;

                ans-=repeat3(p[i][0],p[i][1],
                             p[j][0],p[j][1],
                             p[k][0],p[k][1]);
            }
        }
    }
}

// 四个点：加
void num_4(long long &ans){
    for(int i=0;i<9;i++){
        if(p[i][0]<0 || p[i][0]>n ||
           p[i][1]<0 || p[i][1]>m) continue;

        for(int j=0;j<9;j++){
            if(i==j) continue;
            if(p[j][0]<0 || p[j][0]>n ||
               p[j][1]<0 || p[j][1]>m) continue;

            for(int k=0;k<9;k++){
                if(i==k || j==k) continue;
                if(p[k][0]<0 || p[k][0]>n ||
                   p[k][1]<0 || p[k][1]>m) continue;

                for(int r=0;r<9;r++){
                    if(i==r || j==r || k==r) continue;
                    if(p[r][0]<0 || p[r][0]>n ||
                       p[r][1]<0 || p[r][1]>m) continue;

                    ans+=repeat4(p[i][0],p[i][1],
                                 p[j][0],p[j][1],
                                 p[k][0],p[k][1],
                                 p[r][0],p[r][1]);
                }
            }
        }
    }
}

int main(){
    cin >> bx >> by >> cx >> cy;

    m=by;
    n=bx;

    int temp[9][2]={
        {cx,cy},
        {cx+1,cy+2},
        {cx+1,cy-2},
        {cx-1,cy+2},
        {cx-1,cy-2},
        {cx+2,cy+1},
        {cx+2,cy-1},
        {cx-2,cy+1},
        {cx-2,cy-1}
    };

    for(int i=0;i<9;i++){
        p[i][0]=temp[i][0];
        p[i][1]=temp[i][1];
    }

    long long ans=full_condition(n,m);

    num_1(ans);
    num_2(ans);
    num_3(ans);
    num_4(ans);

    cout << ans << endl;

    return 0;
}
