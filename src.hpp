#include <bits/stdc++.h>
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define per(i,r,l) for(int i=(r);i>=(l);--i)

using namespace std;

const int N = 1e4 + 10;
const int mul = 233, Mod = 998244353;

int query(int x, int y, int z);

int A[N],B[10],pos[10], w[10],a[N];
int p[N];
struct smart{
	int x,y,z,w;
}f[233];

bool check(smart x, int y){
	return x.x==y||x.y==y||x.z==y;
}

int ssss(int l,int r,int t,int ban=0){
	rep(i,1,5) B[i]=0;
	rep(i,l,r){
		B[f[i].x]++;
		B[f[i].y]++;
		B[f[i].z]++;
	}
	rep(i,1,5) if(B[i]==t&&i!=ban) return i;
}

int guess(int n, int Taskid) {
	memset(A, 0, sizeof A);

	// You only need to do something here.
	int cnt=0;
	rep(i,1,n) p[i]=i;
	rep(i,1,5) B[i]=0;
	random_shuffle(p+1,p+n+1);
	rep(i,1,5) rep(j,i+1,5) rep(k,j+1,5)
		f[++cnt]=(smart){i,j,k,query(p[i],p[j],p[k])};
	sort(f+1,f+cnt+1,[](smart x,smart y){return x.w<y.w;});
	w[1]=ssss(1,3,3);
	w[5]=ssss(8,10,3);
	w[4]=ssss(2,3,2,w[1]);
	w[2]=ssss(8,9,2,w[5]);
	if(f[1].x!=w[1]&&f[1].x!=w[2]) w[3]=f[1].x;
	else if(f[1].y!=w[1]&&f[1].y!=w[2]) w[3]=f[1].y;
	else w[3]=f[1].z;
	// rep(i,1,3)
	// rep(i,1,5){
	// 	if(B[i]==1) pos[i]=3;
	// 	else if(B[i]==2) pos[i]=check(f[1],i)?2:4;
	// 	else pos[i]=check(f[1],i)?1:5;
	// 	w[pos[i]]=i;
	// }
	int d,a15;
	rep(i,4,10) if(check(f[i],w[1])&&check(f[i],w[5])){
		a15=f[i].w;
		d=a15-f[1].w;
		break;
	}
	a[3]=(f[10].w-d)/2;
	a[5]=a[3]+d;
	a[1]=a15-a[5];
	a[4]=f[2].w-a[1];
	a[2]=f[9].w-a[5];
	int ww=a[1]+a[2],mn=w[1],smn=w[2],mx=w[5];
	rep(i,1,5) A[p[w[i]]]=a[i];
	rep(i,6,n){
		int x=query(p[mn],p[smn],p[i]),now;
		if(x==ww){
			int y=query(p[i],p[smn],p[mx]);
			now=y-A[p[mx]];
			smn=i;
		}
		else if(x<ww){
			int y=query(p[i],p[smn],p[mx]);
			now=y-A[p[mx]];
			mn=i;
		}
		else now=x-A[p[mn]];
		A[p[i]]=now;
		ww=A[p[smn]]+A[p[mn]];
		if(now>A[p[mx]]) mx=i;
		// if(now!=p[i]) std::cerr << i << std::endl;
	}
	int ret = 0;
	for (int i = n; i; i--) ret = 1ll * (ret + A[i]) * mul % Mod;
	return ret;
}