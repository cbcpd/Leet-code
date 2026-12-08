class Solution {
    public int minimumAverageDifference(int[] nums) {
        int n=nums.length;
        long sum1=0;
        long sum2=0;
        for(int i=0;i<n;i++) sum2+=nums[i];

        int idx=-1;
        long diff=Integer.MAX_VALUE;

        for(int i=0;i<n;i++){
            sum1+=nums[i];
            sum2-=nums[i];
            long calc=0;

            if(i==n-1) 
                calc=Math.abs((sum1/(i+1)));
            else
                calc=Math.abs((sum1/(i+1))-(sum2/(n-1-i)));

            if(calc<diff){
                diff=calc;
                idx=i;
            }
            
        }
        return idx;
    }
}

