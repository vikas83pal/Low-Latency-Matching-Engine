#pragma once

#include <chrono>

#ifdef _WIN32
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include <windows.h>
#else
#include <thread>
#include <mutex>
#include <condition_variable>
#endif

namespace llme {

#ifdef _WIN32
class Mutex {
public:
    Mutex() { InitializeCriticalSection(&cs_); }
    ~Mutex() { DeleteCriticalSection(&cs_); }
    void lock() { EnterCriticalSection(&cs_); }
    void unlock() { LeaveCriticalSection(&cs_); }
    CRITICAL_SECTION* native_handle() { return &cs_; }
private:
    CRITICAL_SECTION cs_;
};

class LockGuard {
public:
    explicit LockGuard(Mutex& m) : m_(m) { m_.lock(); }
    ~LockGuard() { m_.unlock(); }
private:
    Mutex& m_;
};

class UniqueLock {
public:
    explicit UniqueLock(Mutex& m) : m_(m) { m_.lock(); }
    ~UniqueLock() { m_.unlock(); }
    Mutex& mutex() { return m_; }
private:
    Mutex& m_;
};

class ConditionVariable {
public:
    ConditionVariable() { InitializeConditionVariable(&cv_); }
    void notify_one() { WakeConditionVariable(&cv_); }
    void notify_all() { WakeAllConditionVariable(&cv_); }
    
    template <typename Predicate>
    void wait(UniqueLock& lock, Predicate pred) {
        while (!pred()) {
            SleepConditionVariableCS(&cv_, lock.mutex().native_handle(), INFINITE);
        }
    }
private:
    CONDITION_VARIABLE cv_;
};

class Thread {
private:
    template <typename Function>
    struct ThreadData {
        Function fn;
    };

    template <typename Function>
    static DWORD WINAPI ThreadProc(LPVOID param) {
        auto* data = static_cast<ThreadData<Function>*>(param);
        data->fn();
        delete data;
        return 0;
    }

public:
    Thread() : handle_(NULL) {}
    
    template <typename Function>
    explicit Thread(Function f) {
        auto* data = new ThreadData<Function>{f};
        handle_ = CreateThread(
            NULL, 0,
            &ThreadProc<Function>,
            data, 0, NULL
        );
    }
    
    ~Thread() {
        if (handle_) CloseHandle(handle_);
    }

    Thread(const Thread&) = delete;
    Thread& operator=(const Thread&) = delete;

    Thread(Thread&& other) noexcept : handle_(other.handle_) {
        other.handle_ = NULL;
    }

    Thread& operator=(Thread&& other) noexcept {
        if (this != &other) {
            if (handle_) CloseHandle(handle_);
            handle_ = other.handle_;
            other.handle_ = NULL;
        }
        return *this;
    }

    bool joinable() const {
        return handle_ != NULL;
    }

    void join() {
        if (handle_) {
            WaitForSingleObject(handle_, INFINITE);
            CloseHandle(handle_);
            handle_ = NULL;
        }
    }
private:
    HANDLE handle_;
};

namespace this_thread {
    inline void sleep_for(std::chrono::milliseconds ms) {
        Sleep(static_cast<DWORD>(ms.count()));
    }
}

#else
// Standard C++ for Linux / macOS
using Mutex = std::mutex;
using LockGuard = std::lock_guard<std::mutex>;
using UniqueLock = std::unique_lock<std::mutex>;
using ConditionVariable = std::condition_variable;
using Thread = std::thread;
namespace this_thread = std::this_thread;
#endif

} // namespace llme
