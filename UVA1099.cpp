#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <cassert>
#include <cstring>
#include <stack>
#include <set>
#include <cmath>
#include <queue>
#include <iomanip>
#include <climits>
#include <cstdio>
#include <iostream>
#include <sstream>
using namespace std;
int n ;
int x, y;
const int N = 20;
bool f[105][(1 << 15) + 5];
int sum[(1 << 15) + 5] , a[N];
int cnt =0;
vector<int> di[10001];
void init(){
    for (int i = 1; i <= 10000; i++) {
        for (int j = i; j <= 10000; j += i) {
            di[j].push_back(i);
        }
    }
}
int main(){ 
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    init();
    while(true){
        cin >> n;
        if(n ==0 )
            break;
        cin >> x >> y;
        cnt++;
        for(int i = 0 ; i < n;  i++){
            cin >> a[i];
        }
        for(int mask = 0 ; mask < (1 << n) ; mask++){
            sum[mask] = 0;
            for(int i = 0 ; i <= y; i++){
                f[i][mask] = false;
            }
            for(int i = 0 ; i < n; i++){
                if((mask >> i) & 1){
                    sum[mask] += a[i];
                }
            }

        }

        f[0][0] = true;
        for(int mask = 0 ; mask < (1 << n) ; mask++){
            if(__builtin_popcount(mask) == 1){
                for(int w = 1 ; w <= y ; w++){
                    if(sum[mask] % w == 0 && sum[mask] / w  <= x){
                        f[w][mask] = true;
                    }
                }
            }
        }
        for(int mask =  1 ; mask < (1 << n ) ; mask++){
            if (sum[mask] > x * y) continue;
            for(int w : di[sum[mask]]){
                if(w > y)
                    break;
                if(sum[mask] % w != 0)
                    continue;
                int sub1 = (mask - 1) & mask;
                int h = sum[mask] / w;
                while(sub1 != 0){
                    
                    int sub2 = mask ^ sub1;
                    if (sub1 < sub2) {
                        break;
                    }
                    if(sum[sub1] % w == 0 && sum[sub2] % w== 0){
                        f[w][mask] |= (f[w][sub1] & f[w][sub2]);
                    }
                    if(sum[sub1] % h == 0 && sum[sub2] % h == 0){
                        int nw_w1 = sum[sub1] / h;
                        int nw_w2 = sum[sub2]  / h;
                        if (nw_w1 <= y && nw_w2 <= y &&  nw_w1 + nw_w2 == w ) {
                            f[w][mask] |= (f[nw_w1][sub1] & f[nw_w2][sub2]);
                        }
                    }
                    sub1 = (sub1 - 1) & mask;
                }
                
            }
        }
        bool ok = false;

        for(int w = 0 ; w <= y ; w++){
            if(f[w][(1 << n) - 1] == true)
                ok = true;
        }
        if(sum[(1 << n) - 1] != x * y)
            ok = false;
        cout << "Case " << cnt << ": " << ((ok) ? "Yes" :  "No") << endl;
    }
    return 0;
}