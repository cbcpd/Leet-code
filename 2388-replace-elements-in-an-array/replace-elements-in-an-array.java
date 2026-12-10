class Solution {
    public int[] arrayChange(int[] nums, int[][] operations) {

        HashMap<Integer, Integer> map = new HashMap<>();

        // Step 1: Store each number with its index
        for (int i = 0; i < nums.length; i++) {
            map.put(nums[i], i);
        }

        // Step 2: Process all operations
        for (int[] operation : operations) {

            int oldValue = operation[0];
            int newValue = operation[1];

            // Step 3: Find the index of oldValue
            int index = map.get(oldValue);

            // Step 4: Update the array
            nums[index] = newValue;

            // Step 5: Update the HashMap
            map.remove(oldValue);
            map.put(newValue, index);
        }

        // Step 6: Return the updated array
        return nums;
    }
}