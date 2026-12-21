
#include<iostream>
using namespace std;
long long dp[125];
int main() {
    dp[0]=1;
    for(int coin =1;coin<=120;coin++){
        for (int j=coin ;j<=120;j++){
            dp[j]+=dp[j-coin];
        }
    }
    int N;
    while(cin >> N){
        cout << dp[N] << "\n";
    }
    return 0;
}