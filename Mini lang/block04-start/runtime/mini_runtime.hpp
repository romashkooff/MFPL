/*
 * Educational Mini compiler runtime.
 * Supports documented Mini 1.0 programs on the intentional happy path.
 * Diagnostics and edge-case handling are intentionally limited.
 * See the project specification and documented limitations.
 */

#pragma once

#include <iostream>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
#include <variant>

namespace mini {

using Value = std::variant<std::monostate, double, bool, std::string>;

class RuntimeError final : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

inline double requireNumber(const Value &value, const char *context) {
  if (const auto *number = std::get_if<double>(&value)) {
    return *number;
  }
  throw RuntimeError(std::string(context) + " must be number");
}

inline bool requireBool(const Value &value, const char *context) {
  if (const auto *boolean = std::get_if<bool>(&value)) {
    return *boolean;
  }
  throw RuntimeError(std::string(context) + " must be bool");
}

enum class BinaryValueOp {
  Add,
  Subtract,
  Multiply,
  Divide,
  Less,
  LessEqual,
  Greater,
  GreaterEqual,
  Equal,
  NotEqual
};

// BEGIN STUDENT TASK B04
inline Value applyBinary(const BinaryValueOp operation,
                         const Value &left, const Value &right) {
  switch (operation) {
  case BinaryValueOp::Add: {
    const auto *left_number = std::get_if<double>(&left);
    const auto *right_number = std::get_if<double>(&right);
    if (left_number != nullptr && right_number != nullptr) {
      return Value{*left_number + *right_number};
    }

    const auto *left_string = std::get_if<std::string>(&left);
    const auto *right_string = std::get_if<std::string>(&right);
    if (left_string != nullptr && right_string != nullptr) {
      return Value{*left_string + *right_string};
    }

    throw RuntimeError("operator '+' expects two numbers or two strings");
  }
  case BinaryValueOp::Subtract: {
    const double left_number = requireNumber(left, "left operand of '-'");
    const double right_number = requireNumber(right, "right operand of '-'");
    return Value{left_number - right_number};
  }
  case BinaryValueOp::Multiply: {
    const double left_number = requireNumber(left, "left operand of '*'");
    const double right_number = requireNumber(right, "right operand of '*'");
    return Value{left_number * right_number};
  }
  case BinaryValueOp::Divide: {
    const double left_number = requireNumber(left, "left operand of '/'");
    const double right_number = requireNumber(right, "right operand of '/'");
    if (right_number == 0.0) {
      throw RuntimeError("division by zero");
    }
    return Value{left_number / right_number};
  }
  case BinaryValueOp::Less: {
    const double left_number = requireNumber(left, "left operand of '<'");
    const double right_number = requireNumber(right, "right operand of '<'");
    return Value{left_number < right_number};
  }
  case BinaryValueOp::LessEqual: {
    const double left_number = requireNumber(left, "left operand of '<='");
    const double right_number = requireNumber(right, "right operand of '<='");
    return Value{left_number <= right_number};
  }
  case BinaryValueOp::Greater: {
    const double left_number = requireNumber(left, "left operand of '>'");
    const double right_number = requireNumber(right, "right operand of '>'");
    return Value{left_number > right_number};
  }
  case BinaryValueOp::GreaterEqual: {
    const double left_number = requireNumber(left, "left operand of '>='");
    const double right_number = requireNumber(right, "right operand of '>='");
    return Value{left_number >= right_number};
  }
  case BinaryValueOp::Equal:
    return Value{left == right};
  case BinaryValueOp::NotEqual:
    return Value{left != right};
  }

  throw RuntimeError("unsupported binary operation");
}
// END STUDENT TASK B04

inline Value addValues(const Value &left, const Value &right) {
  return applyBinary(BinaryValueOp::Add, left, right);
}

inline Value subtractValues(const Value &left, const Value &right) {
  return applyBinary(BinaryValueOp::Subtract, left, right);
}

inline Value multiplyValues(const Value &left, const Value &right) {
  return applyBinary(BinaryValueOp::Multiply, left, right);
}

inline Value divideValues(const Value &left, const Value &right) {
  return applyBinary(BinaryValueOp::Divide, left, right);
}

inline Value negateValue(const Value &value) {
  return Value{-requireNumber(value, "operand of unary '-'")};
}

inline Value logicalNotValue(const Value &value) {
  return Value{!requireBool(value, "operand of '!'")};
}

inline Value lessValues(const Value &left, const Value &right) {
  return applyBinary(BinaryValueOp::Less, left, right);
}

inline Value lessEqualValues(const Value &left, const Value &right) {
  return applyBinary(BinaryValueOp::LessEqual, left, right);
}

inline Value greaterValues(const Value &left, const Value &right) {
  return applyBinary(BinaryValueOp::Greater, left, right);
}

inline Value greaterEqualValues(const Value &left, const Value &right) {
  return applyBinary(BinaryValueOp::GreaterEqual, left, right);
}

inline Value equalValues(const Value &left, const Value &right) {
  return applyBinary(BinaryValueOp::Equal, left, right);
}

inline Value notEqualValues(const Value &left, const Value &right) {
  return applyBinary(BinaryValueOp::NotEqual, left, right);
}

inline std::string formatValueForOutput(const Value &value) {
  if (const auto *number = std::get_if<double>(&value)) {
    std::ostringstream output;
    output.imbue(std::locale::classic());
    output << *number;
    return output.str();
  }
  if (const auto *boolean = std::get_if<bool>(&value)) {
    return *boolean ? "true" : "false";
  }
  if (const auto *string = std::get_if<std::string>(&value)) {
    return *string;
  }
  return "nil";
}

inline void printValue(const Value &value) {
  std::cout << formatValueForOutput(value) << '\n';
}

} // namespace mini
