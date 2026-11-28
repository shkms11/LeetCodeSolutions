class LRUCache {
private:
    int capacity;

    list<int> lru;
    unordered_map<int, int> mp;
    unordered_map<int, list<int>::iterator> position;

    void moveToFront(int key) {
        lru.erase(position[key]);
        lru.push_front(key);
        position[key] = lru.begin();
    }

public:
    LRUCache(int capacity) {
        this->capacity = capacity;
    }

    int get(int key) {
        if (mp.find(key) == mp.end())
            return -1;

        moveToFront(key);

        return mp[key];
    }

    void put(int key, int value) {

        // Key already exists
        if (mp.find(key) != mp.end()) {
            mp[key] = value;
            moveToFront(key);
            return;
        }

        // Cache is full
        if (mp.size() == capacity) {
            int lruKey = lru.back();

            lru.pop_back();
            mp.erase(lruKey);
            position.erase(lruKey);
        }

        // Insert new key
        lru.push_front(key);
        mp[key] = value;
        position[key] = lru.begin();
    }
};
/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */
