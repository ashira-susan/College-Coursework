#ifndef BILLING_HPP
#define BILLING_HPP

namespace cafe {

// Integer paise; fractions of a paisa are dropped, matching the GST macro.
inline long long gst(long long paise) { return paise * 5 / 100; }
inline long long discountOf(long long paise, int percent) { return paise * percent / 100; }

}  // namespace cafe
#endif
