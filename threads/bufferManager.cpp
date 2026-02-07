// Context : I am creating a sample buffer manager to understand threading and synchronization in C++.

struct FrameDescriptor {
    bool dirtyBit = false;
    int pageID = -1; 
    int pinCount = 0;
};



