//#include<bits/stdc++.h>
//#define task main
//#define ll long long
//#define endl "\n"
//#define ii pair<ll,ll>
//#define fi first
//#define se second
//#define pb push_back
//using namespace std;
//const int N=1e6+5;
//const ll MOD=1e9+7;
//const ll oo=1e18;
//void build (vector<ll>&a, vector<ll>&t, ll st, ll e, ll id)
//{
//    t[id] = 0;
//    pl[id] = 0;
//    mul[id] = 1;
//    if (st==e)
//    {
//        t[id]=a[st];
//    }
//    else
//    {
//        ll m=(st+e)/2;
//        build(a,t,st,m,2*id+1);
//        build(a,t,m+1,e,2*id+2);
//        t[id]=t[2*id]+t[2*id+1];
//    }
//}
//ll query (vector<ll>&t, ll st, ll e, ll L, ll R, ll id)
//{
//    if (L < st || e < R)
//    {
//        return 0;
//    }
//    if (L <= st && e <= R)
//    {
//        return t[id];
//    }
//    push(id,L,R);
//    ll m = (st+e)/2;
//    ll rS = query(t,st,m,L,R,2*id);
//    ll lS = query(t,m+1,e,L,R,2*id+1);
//    return rS+lS;
//}
//void update (vector<ll>&t ,ll st, ll e, ll idx ,ll val, ll id, ll L ,ll R)
//{
//    if (v < L || R < u) return;
//
//    if (u <= L && R <= v) {
//        if (type == 1) apply(id, l, r, 1, w);
//        else apply(id, l, r, w, 0);
//        return;
//    }
//    push(id,l,r);
//    ll m= (L+R)/2;
//    update(id * 2, L, m, u, v, w, type);
//    update(id * 2 + 1, m + 1, R, u, v, w, type);
//    st[id] = st[id * 2] + st[id * 2 + 1]
//}
//void push (ll id, ll L, ll R)
//{
//    if (pl[id]==0 && mul[id]==1)
//    {
//        return;
//    }
//    ll m=(L+R)/2;
//    apply(id*2,L,m,mul[id],pl[id]);
//    apply(id*2+1,m+1,R,mul[id],pl[id]);
//    mul[id]=1;
//    pl[id]=0;
//}
//void apply(ll id, ll L, ll R, ll m ,ll a)
//{
//    t[id] = t[i]*m+a*(r-l+1);
//    mul[id] *= m;
//    pl[id] += pl[id]*m+a;
//}
//signed main() {
//    ios_base::sync_with_stdio(false);
//    cin.tie(nullptr);cout.tie(nullptr);
//    freopen(task".inp","r",stdin);
//    freopen(task".out","w",stdout);
//    cin >> n >> q;
//    vector<ll>a;
//    vector<ll>t(4*n,0);
//    vector<ll>mul(4*n,1);
//    vector<ll>pl(4*n,1);
//    build(a,t,0,n-1,0);
//    while (q--)
//    {
//        cin >> type >> L >> R;
//        if (type == 1 || type == 2)
//        {
//            u
//        }
//        else
//        {
//            cout << query(t,0,n-1,L,R,0) << endl;
//        }
//    }
//
//}

#include<bits/stdc++.h>
#define task "QUERY"
#define ll long long
#define endl "\n"
#define ii pair<ll,ll>
#define fi first
#define se second
#define pb push_back
using namespace std;

const int N=1e6+5;
const ll MOD=1e9+7;
const ll oo=1e18;

int n,q,type;
ll L,R,W;

void build(vector<ll>&t, vector<ll>&pl, vector<ll>&mul,
           ll st, ll e, ll id)
{
    t[id]=0;
    pl[id]=0;
    mul[id]=1;

    if(st==e) return;

    ll m=(st+e)/2;
    build(t,pl,mul,st,m,2*id+1);
    build(t,pl,mul,m+1,e,2*id+2);
}

void apply(vector<ll>&t, vector<ll>&pl, vector<ll>&mul,
           ll id, ll L, ll R, ll m, ll a)
{
    t[id]=t[id]*m+a*(R-L+1);
    mul[id]*=m;
    pl[id]=pl[id]*m+a;
}

void push(vector<ll>&t, vector<ll>&pl, vector<ll>&mul,
          ll id, ll L, ll R)
{
    if(pl[id]==0 && mul[id]==1) return;

    if(L==R) return;

    ll m=(L+R)/2;

    apply(t,pl,mul,2*id+1,L,m,mul[id],pl[id]);
    apply(t,pl,mul,2*id+2,m+1,R,mul[id],pl[id]);

    pl[id]=0;
    mul[id]=1;
}

void update(vector<ll>&t, vector<ll>&pl, vector<ll>&mul,
            ll st, ll e, ll u, ll v, ll w, ll type, ll id)
{
    if(v<st || e<u) return;

    if(u<=st && e<=v)
    {
        if(type==1) apply(t,pl,mul,id,st,e,1,w);
        else apply(t,pl,mul,id,st,e,w,0);
        return;
    }

    push(t,pl,mul,id,st,e);

    ll m=(st+e)/2;

    update(t,pl,mul,st,m,u,v,w,type,2*id+1);
    update(t,pl,mul,m+1,e,u,v,w,type,2*id+2);

    t[id]=t[2*id+1]+t[2*id+2];
}

ll query(vector<ll>&t, vector<ll>&pl, vector<ll>&mul,
         ll st, ll e, ll L, ll R, ll id)
{
    if(R<st || e<L) return 0;

    if(L<=st && e<=R) return t[id];

    push(t,pl,mul,id,st,e);

    ll m=(st+e)/2;

    return query(t,pl,mul,st,m,L,R,2*id+1)
         + query(t,pl,mul,m+1,e,L,R,2*id+2);
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    freopen(task".inp","r",stdin);
    freopen(task".out","w",stdout);

    cin>>n>>q;

    vector<ll>t(4*n,0);
    vector<ll>pl(4*n,0);
    vector<ll>mul(4*n,1);

    build(t,pl,mul,0,n-1,0);

    while(q--)
    {
        cin>>type>>L>>R;

        L--;
        R--;

        if(type==1 || type==2)
        {
            cin>>W;
            update(t,pl,mul,0,n-1,L,R,W,type,0);
        }
        else
        {
            cout<<query(t,pl,mul,0,n-1,L,R,0)<<endl;
        }
    }

    return 0;
}
