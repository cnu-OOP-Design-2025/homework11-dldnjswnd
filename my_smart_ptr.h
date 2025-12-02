#pragma once

template <typename T>
class my_shared_ptr
{
private:
    T *ptr;
    size_t *refCount;

public:
    // 생성자
    explicit my_shared_ptr(T *p = nullptr)
        : ptr(p), refCount(new size_t(1)) {}

    // 복사 생성자
    my_shared_ptr(const my_shared_ptr &other)
        : ptr(other.ptr), refCount(other.refCount)
    {
        // 같은 리소스를 공유하므로 참조 카운트를 증가
        if (refCount)
        {
            ++(*refCount);
        }
    }

    // 대입 연산자
    my_shared_ptr &operator=(const my_shared_ptr &other)
    {
        if (this != &other)
        {
            // 먼저 내가 가지고 있는 리소스를 정리
            release();

            // 다른 shared_ptr이 가리키는 리소스를 공유
            ptr = other.ptr;
            refCount = other.refCount;

            // 참조 카운트 증가
            if (refCount)
            {
                ++(*refCount);
            }
        }
        return *this;
    }

    // 소멸자
    ~my_shared_ptr()
    {
        release();
    }

    // 참조 해제 (내가 가진 소유권을 내려놓는 내부용 함수)
    void release()
    {
        if (refCount)
        {
            // 이 객체가 참조를 하나 줄임
            if (--(*refCount) == 0)
            {
                // 마지막 참조라면 실제 리소스와 카운트 삭제
                delete ptr;
                delete refCount;
            }
            // 이 shared_ptr은 더 이상 아무 것도 관리하지 않음
            ptr = nullptr;
            refCount = nullptr;
        }
    }

    // 접근 연산자
    T &operator*() const { return *ptr; }
    T *operator->() const { return ptr; }

    // 참조 카운트 확인
    size_t use_count() const { return *refCount; }

    // get() 기능: raw 포인터 리턴
    T *get() const { return ptr; }

    // reset() 기능: 새로운 포인터로 교체
    void reset(T *p = nullptr)
    {
        // 현재 리소스 소유권 정리
        release();
        // 새 리소스를 단독 소유
        ptr = p;
        refCount = new size_t(1);
    }
};

// ------------------------------------------------------------

template <typename T>
class my_unique_ptr
{
private:
    T *ptr;

public:
    // 생성자
    explicit my_unique_ptr(T *p = nullptr) : ptr(p) {}

    // 소멸자
    ~my_unique_ptr()
    {
        delete ptr;
    }

    // 복사 금지
    my_unique_ptr(const my_unique_ptr &) = delete;
    my_unique_ptr &operator=(const my_unique_ptr &) = delete;

    // 이동 생성자: other가 관리하는 자원의 소유권을 가져옴
    my_unique_ptr(my_unique_ptr &&other) noexcept
        : ptr(nullptr)
    {
        // other가 가진 포인터만 뺏어오고, other는 비워둠
        ptr = other.ptr;
        other.ptr = nullptr;
    }

    // 이동 대입 연산자: 기존 unique_ptr이 관리하던 자원을 해제하고,
    // 다른 unique_ptr가 관리하는 자원의 소유권을 가져옴
    my_unique_ptr &operator=(my_unique_ptr &&other) noexcept
    {
        if (this != &other)
        {
            // 내가 이미 들고 있던 자원 정리
            delete ptr;
            // 소유권 이동
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }

    // 포인터 접근
    T &operator*() const { return *ptr; }
    T *operator->() const { return ptr; }

    // get() 메서드
    T *get() const { return ptr; }

    // release() 메서드: 내부 포인터를 반환하고, ptr은 nullptr로 초기화
    T *release()
    {
        T *tmp = ptr;
        ptr = nullptr;
        return tmp;
    }

    // reset() 메서드
    void reset(T *p = nullptr)
    {
        delete ptr;
        ptr = p;
    }
};
