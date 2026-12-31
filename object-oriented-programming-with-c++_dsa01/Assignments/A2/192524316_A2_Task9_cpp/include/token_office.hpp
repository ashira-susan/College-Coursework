#ifndef TOKEN_OFFICE_HPP
#define TOKEN_OFFICE_HPP

#include <mutex>

namespace cafe {

// One object per block: separate series that restart each morning.
class TokenOffice {
public:
    int issue(int yyyymmdd);       // next number for that day
    bool serve();                  // false if nobody is waiting
    int waiting() const;

private:
    mutable std::mutex lock_;
    int date_{0};
    int last_{0};
    int waiting_{0};
};

}  // namespace cafe
#endif
