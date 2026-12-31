#include "token_office.hpp"

namespace cafe {

int TokenOffice::issue(int yyyymmdd)
{
    const std::lock_guard<std::mutex> guard{lock_};
    if (date_ != yyyymmdd) {       // new morning: restart at 1
        date_ = yyyymmdd;
        last_ = 0;
        waiting_ = 0;
    }
    ++waiting_;
    return ++last_;
}

bool TokenOffice::serve()
{
    const std::lock_guard<std::mutex> guard{lock_};
    if (waiting_ == 0) return false;
    --waiting_;
    return true;
}

int TokenOffice::waiting() const
{
    const std::lock_guard<std::mutex> guard{lock_};
    return waiting_;
}

}  // namespace cafe
