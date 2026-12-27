class LRUCache {
public:
    struct LRUnode {
        int val, key;
        LRUnode *prev;
        shared_ptr<LRUnode> next;

        LRUnode(int& v, int& k, LRUnode*& tail) {
            val = v;
            key = k;
            prev = tail;
            next = nullptr;
        }
    };

    LRUCache(int capacity) {
        count = capacity;
        head = nullptr;
        tail = nullptr;
    }

    int get(int key) {
        if (!r[key]) {return -1;}
        modify(key);
        return r[key]->val;
    }

    void put(int key, int value) {
        if (r[key]) {
            r[key]->val = value;
            modify(key);
            return;
        }

        if (count > 0) {
            count--;
            buildTail(value, key);
        }
        else {
            r[head->key] = nullptr;
            head->key = key;
            head->val = value;
            r[key] = head.get();
            modify(key);
        }

        return;
    }

private:
    int count;
    shared_ptr<LRUnode> head;
    LRUnode* tail;
    unordered_map<int, LRUnode*> r;

    void modify(int& key) {
        LRUnode* c = r[key];

        auto n = c->next;
        if (!n) {return;}

        int value = c->val;
        LRUnode* p = c->prev;

        if (p) {p->next = n;}
        else {head = n;}

        n->prev = p;
        buildTail(value, key);
    }

    void buildTail(int& v, int& k) {
        if (!head) {
            head.reset((tail = new LRUnode(v, k, tail)));
        }
        else {
            tail = new LRUnode(v, k, tail);
            (tail->prev->next).reset(tail);
        }

        r[k] = tail;
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */
