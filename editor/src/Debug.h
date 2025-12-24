#ifdef NDEBUG
    #define LOG(msg) ((void)0)
#else
    #include <iostream>
    #define LOG(msg) std::cout << "[DEBUG] " << msg << '\n'
#endif
