class Codec {
public:

    // Encodes a list of strings to a single string.
    string encode(vector<string>& strs) {
        // TC- O(n*l)
        string coded;
        for(auto& word:strs)
            coded += to_string(word.size())+"#"+word;
        return coded;
    }

    // Decodes a single string to a list of strings.
    vector<string> decode(string s) {
        // TC- O(n*l)
        vector<string> decoded;
        int i=0;
        int n = s.size();

        while(i<n){
            string word_len;
            while(i<n and isdigit(s[i]))
                word_len += s[i++];
            // cout<<word_len<<endl;
            string word;
            int length = stoi(word_len);
            for(int k=0; k<length; k++)
                word += s[i+k+1];
            // cout<<word<<endl;
            i += length+1;
            // cout<<i<<endl;
            decoded.push_back(word);
        }

        return decoded;
    }
};

// Your Codec object will be instantiated and called as such:
// Codec codec;
// codec.decode(codec.encode(strs));

// hello# ,world -- 6#hello##6,world
// hello#, world -- #7hello#,#5world
// hello #,world -- #5hello#7world