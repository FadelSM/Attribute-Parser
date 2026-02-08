#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    cin.ignore();

    unordered_map<string, string> mp;
    vector<string> tagStack;

    for (int i = 0; i < n; i++) {
        string line;
        getline(cin, line);

        // closing tag
        if (line.substr(0, 2) == "</") {
            tagStack.pop_back();
        }
        // opening tag
        else {
            // remove < and >
            line.erase(0, 1);
            line.pop_back();

            stringstream ss(line);
            string tag;
            ss >> tag;

            tagStack.push_back(tag);

            string attr, eq, val;
            while (ss >> attr >> eq >> val) {
                // remove quotes from value
                val = val.substr(1, val.length() - 2);

                // build full key
                string key = tagStack[0];
                for (int j = 1; j < tagStack.size(); j++) {
                    key += "." + tagStack[j];
                }
                key += "~" + attr;

                mp[key] = val;
            }
        }
    }

    // process queries
    while (q--) {
        string query;
        getline(cin, query);

        if (mp.find(query) != mp.end())
            cout << mp[query] << endl;
        else
            cout << "Not Found!" << endl;
    }

    return 0;
}
