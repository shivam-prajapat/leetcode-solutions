class Solution {
public:
    void solve(int i , int j ,int k){
        return;
    }
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int>diff(n+1,0);

        for(int i = 0 ; i<n ;i++){
            if(lights[i]>0){
                int L = max(0, i - lights[i]);
                int R = min(n-1,i+lights[i]);
                solve(1,2,3);

                diff[L]++;

                if(R+1 <n)diff[R+1]--;
            }
        }

        

        vector<int>covered(n,0);

        int cur = 0;

        for(int i = 0 ; i<n;i++){
            cur+=diff[i];
            if(cur>0) covered[i]=1;
        }

        int ans = 0;

        for(int i = 0 ; i<n;){
            if(covered[i]){
                i++;
                continue;
            }

            int pos = min(n-1, pos+1);
            int L = max(0,pos-1);
            int R = min(n-1, i+1);

            for(int k = L; k<=R ; k++){
                covered[k]=1;
            }
            ans++;
            i+=3;
            while(i<n && covered[i])i++;
        }

        return ans;
    }
};