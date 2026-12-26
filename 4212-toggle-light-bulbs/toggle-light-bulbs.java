class Solution {
    public List<Integer> toggleLightBulbs(List<Integer> bulbs) {
        List<Integer> result = new ArrayList<>();
        Collections.sort(bulbs);
        for(int i=0;i<bulbs.size();i++){
            if(!result.isEmpty() && result.get(result.size() - 1) == bulbs.get(i)){
                result.remove(result.size() - 1);
            }else{
                result.add(bulbs.get(i));
            }
        }
        return result;
    }
}