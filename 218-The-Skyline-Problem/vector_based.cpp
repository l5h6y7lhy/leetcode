class Solution {
public:
    struct Event {
        int xc, height;
        bool start;

        Event(int x, int h, bool s) {
            xc     = x;
            height = h;
            start  = s;
        }

        bool operator<(const Event& other) const {
            if (xc < other.xc) {return true;}
            if (xc > other.xc) {return false;}
            if (start && !other.start) {return true;}
            if (!start && other.start) {return false;}
            if (start && other.start) {return height >= other.height;}
            return height <= other.height;
        }
    };

    vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {
        vector<Event> r;
        map<int, int> hr;
        hr[0] = 1;

        vector<int> tmp;
        tmp.resize(2);
        vector<vector<int>> result;

        for (int i = 0; i < buildings.size(); i++) {
            r.emplace_back(buildings[i][0], buildings[i][2], true);
            r.emplace_back(buildings[i][1], buildings[i][2], false);
        }

        sort(r.begin(), r.end());

        for (size_t i = 0; i < r.size(); i++) {
            if (r[i].start) {
                if (r[i].height > hr.rbegin()->first) {
                    tmp[0] = r[i].xc;
                    tmp[1] = r[i].height;
                    result.push_back(tmp);
                }

                hr[r[i].height]++;
                continue;
            }

            hr[r[i].height]--;
            if (!hr[r[i].height]) {hr.erase(r[i].height);}

            if (r[i].height > hr.rbegin()->first) {
                tmp[0] = r[i].xc;
                tmp[1] = hr.rbegin()->first;
                result.push_back(tmp);
            }
        }

        return result;
    }
};
