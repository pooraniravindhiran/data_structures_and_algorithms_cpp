/**
 * // This is the Master's API interface.
 * // You should not implement it, or speculate about its implementation
 * class Master {
 *   public:
 *     int guess(string word);
 * };
 */
// TC- O(n^2)
// SC- O(n)

class Solution {
private:
    int match(string a, string b){
        int count = 0;
        for(int i=0; i<6; i++){
            if(a[i]==b[i])
                count++;
        }
        return count;
    }

public:
    void findSecretWord(vector<string>& words, Master& master) {
        vector<string> candidates = words;

        while(!candidates.empty()){

            // pick a word from candidates
            string guess;
            int best = INT_MAX;
            for(string w:candidates){
                vector<int> buckets(7, 0); // there can be 0 matching too

                for(string candidate:candidates){
                    int m = match(w, candidate);
                    buckets[m]++;
                }

                int largest = *max_element(buckets.begin(), buckets.end());

                if(largest<best){
                    best = largest;
                    guess = w;
                }
            }

            // call master and get num of exact matches
            int matches = master.guess(guess);
            if(matches==6)
                return;
            

            // prune candidates by retaining only words who have those matches
            vector<string> remaining;
            for(string word:candidates){
                if(match(guess,word)==matches)
                    remaining.push_back(word);
            }

            candidates = remaining;

        }
    }
};