// This code show implementation of HashMap which 
//  - open chaining 
//  - thread safe 
//  - have to total number of bucket 10 
//  - key can be int and value can be int 


#include<iostream>
#include<vector>
#include<list>
#include<algorithm> 
#include<mutex>
#include<thread>

using namespace std;


template <typename K, typename V>
class HashMap {
    private: 
        struct Node {
            public:
                K key;
                V value;
                Node(K k, V v): key(k), value(v) {}
        };

        struct Bucket {
            list<Node> chain;
            mutex bucket_mtx; 
        };

        mutex table_mtx;

        vector<Bucket> table; // bucket array 
        int numBucket; 
        int size; 

        int getHash(K key) {
            return hash<K>{}(key) % numBucket;
        }
        
        int getSize() {
            lock_guard<mutex> lock(table_mtx);
            return size;
        }

    public:
        HashMap(int capacity = 10): numBucket(capacity), size(0), table(capacity) {}

        void put(K key, V value) {

            int index = getHash(key); 

            auto & bucket = table[index];
            lock_guard<mutex> lock(bucket.bucket_mtx);
            auto it = find_if ( bucket.chain.begin(), bucket.chain.end(), 
                                    [=](Node & entry) {
                                        return entry.key == key;
                                    }
                );
            if(it != bucket.chain.end()) {
                it->value = value;
            }
            bucket.chain.emplace_back(key, value);

        }

        bool get(K key, V& value) {
            int index = getHash(key);
            auto & bucket = table[index];
            lock_guard<mutex> lock(bucket.bucket_mtx);
            for(const auto & node : bucket.chain){
                if (node.key == key) {
                    value = node.value;
                    return true;
                }
            }
            return false; 
        }

        void remove(K key) {
            int index = getHash(key);
            auto & bucket = table[index];
            lock_guard<mutex> lock(bucket.bucket_mtx);
            erase_if(bucket.chain, 
                [key](Node & node) { return node.key == key; }
            );
        }

};

int main () {
    
    HashMap<char, int> hm;
    
    // Thread 1: Put operations
    thread t1([&hm]() {
        hm.put('a', 10);
        hm.put('b', 20);
        hm.put('c', 11);
        cout << "Thread 1: Put operations completed" << endl;
    });
    
    // Thread 2: Get operations
    thread t2([&hm]() {
        int value;
        if(hm.get('a', value)) cout << "Thread 2: get('a') = " << value << endl;
        if(hm.get('b', value)) cout << "Thread 2: get('b') = " << value << endl;
        if(hm.get('c', value)) cout << "Thread 2: get('c') = " << value << endl;
    });
    
    // Thread 3: More put operations
    thread t3([&hm]() {
        hm.put('d', 30);
        hm.put('e', 40);
        cout << "Thread 3: Put operations completed" << endl;
    });
    
    // Thread 4: Remove and get operations
    thread t4([&hm]() {
        int value;
        hm.remove('a');
        if(hm.get('a', value)) {
            cout << "Thread 4: get('a') = " << value << endl;
        } else {
            cout << "Thread 4: Key 'a' not found after removal" << endl;
        }
    });
    
    // Wait for all threads to complete
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    
    cout << "All threads completed" << endl;
    


    
    return 0;
}