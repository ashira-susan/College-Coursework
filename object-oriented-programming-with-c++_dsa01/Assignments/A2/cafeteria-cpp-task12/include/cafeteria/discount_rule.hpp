#ifndef CAFETERIA_DISCOUNT_RULE_HPP
#define CAFETERIA_DISCOUNT_RULE_HPP

#include "cafeteria/types.hpp"

namespace cafeteria {

static_assert(kComboDiscountPercent > kStudentDiscountPercent,
              "chooseDiscount assumes the combo discount is the larger one");

// Discounts never combine: the customer gets the single best one.
constexpr Discount chooseDiscount(bool isStudent, bool isCombo) {
    if (isCombo) return Discount::Combo;
    if (isStudent) return Discount::Student;
    return Discount::None;
}

}  // namespace cafeteria

#endif
