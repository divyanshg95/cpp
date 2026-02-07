#include<iostream>
#include<vector>
#include<list>
#include<unordered_map>
#include<thread>
#include<mutex>. 

using namespace std;

#define PAGE_SIZE 4096

struct FrameDiscriptor {
    int frameId = -1;
    int page_id = -1;
    bool is_dirty = false;
    int pin_count = 0;
    
    FrameDiscriptor(int id) {
        frameId = id;
    }

    
};

class BufferPoolManager {
    int pool_size;
    char * buffer;


    vector<FrameDiscriptor> frames; 
    list<int>  free_list; 
    unordered_map<int, list<FrameDiscriptor>::iterator> table;
    list<FrameDiscriptor> lru;

    mutex global_mutex;

    

    public: 
    BufferPoolManager(int size) {
        pool_size = size;
        buffer = new char[PAGE_SIZE * pool_size];

        for (int i = 0; i < pool_size; i ++) {
            auto  f = FrameDiscriptor(i);
            free_list.push_back(f);
        }
    }

    ~BufferPoolManager() {
        delete buffer;
    }



    char* get(int pageId){
        lock_guard<mutex> lock(global_mutex);
    }

    void release(int pageId, bool is_dirty) {

    }




    
}