#ifndef ARDUINO_H
#define ARDUINO_H

#include <iostream>
#include <iomanip>
#include <cstdint>
#include <cmath>
#include <chrono>

#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif

#ifndef PROGMEM
#define PROGMEM
#endif

#ifndef F
#define F(str) (str)
#endif

// Arduino types
typedef uint8_t byte;

// Time functions
inline unsigned long millis() {
    static auto start = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();
}

inline unsigned long micros() {
    static auto start = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(now - start).count();
}

inline void delay(unsigned long ms) {}
inline void delayMicroseconds(unsigned long us) {}

// Math functions
using std::abs;
using std::fabs;
using std::sqrt;
using std::pow;
using std::sin;
using std::cos;
using std::tan;

// Serial mock
class SerialClass {
public:
    void begin(unsigned long baud) {
        std::cout << "[Serial.begin " << baud << "]" << std::endl;
    }
    
    void print(const char* str) {
        std::cout << str;
    }
    
    template<typename T>
    void print(T val) {
        std::cout << val;
    }
    
    void print(float val, int prec = 2) {
        std::cout << std::fixed << std::setprecision(prec) << val;
    }
    
    void print(double val, int prec = 2) {
        std::cout << std::fixed << std::setprecision(prec) << val;
    }
    
    void println(const char* str) {
        print(str);
        std::cout << std::endl;
    }
    
    template<typename T>
    void println(T val) {
        print(val);
        std::cout << std::endl;
    }
    
    void println() {
        std::cout << std::endl;
    }
    
    void println(float val, int prec = 2) {
        print(val, prec);
        std::cout << std::endl;
    }
    
    void println(double val, int prec = 2) {
        print(val, prec);
        std::cout << std::endl;
    }
};

extern SerialClass Serial;

#endif // ARDUINO_H
