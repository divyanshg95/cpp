

// They are classes that can only be used as base classes, and thus are allowed to have virtual member functions without definition (known as pure virtual functions). The syntax is to replace their definition by =0 (an equal sign and a zero):


// Notice that area has no definition; this has been replaced by =0, which makes it a pure virtual function. Classes that contain at least one pure virtual function are known as abstract base classes.

// Abstract base classes cannot be used to instantiate objects.
//It can be used to create pointers to it, and take advantage of all its polymorphic abilities. 


