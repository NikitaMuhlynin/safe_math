#pragma once

#include <limits.h>

namespace safe_math {

    enum ErrorCode {
        ERROR_OK = 0,
        ERROR_OVERFLOW = 1,
        ERROR_DIVISION_BY_ZERO = 2,
        ERROR_NEGATIVE_ARGUMENT = 3,
        ERROR_NEGATIVE_EXPONENT = 4
    };

    struct Result {
        long long value;
        ErrorCode error;
    };

    inline Result make_result(long long value, ErrorCode error) {
        Result result;
        result.value = value;
        result.error = error;
        return result;
    }

    inline Result add(long long left, long long right) {
        if (right > 0 && left > LLONG_MAX - right)
            return make_result(0, ERROR_OVERFLOW);

        if (right < 0 && left < LLONG_MIN - right) 
            return make_result(0, ERROR_OVERFLOW);

        return make_result(left + right, ERROR_OK);
    }

    inline Result subtract(long long left, long long right) {
        if (right > 0 && left < LLONG_MIN + right) 
            return make_result(0, ERROR_OVERFLOW);

        if (right < 0 && left > LLONG_MAX + right)
            return make_result(0, ERROR_OVERFLOW);

        return make_result(left - right, ERROR_OK);        
    }

    inline Result multiply(long long left, long long right) {
        if (left == 0 && right == 0)
            return make_result(0, ERROR_OK);

        if (left > 0) {
            if (right > 0) {
                if (left > LLONG_MAX / right) {
                    return make_result(0, ERROR_OVERFLOW);
                }
            } else {
                if (right < LLONG_MIN / left) {
                    return make_result(0, ERROR_OVERFLOW);
                }
            }
        } else {
            if (right > 0) {
                if (left < LLONG_MIN / right) {
                    return make_result(0, ERROR_OVERFLOW);
                }
            } else {
                if (right < LLONG_MAX / left) {
                    return make_result(0, ERROR_OVERFLOW);
                }
            }
        }

        return make_result(left * right, ERROR_OK);
    }

    inline Result divide(long long left, long long right) {
        if (right == 0) 
            return make_result(0, ERROR_DIVISION_BY_ZERO);

        if (left == LLONG_MIN && right == -1) 
            return make_result(0, ERROR_OVERFLOW);

        return make_result(left / right, ERROR_OK);
    }

    inline Result power(long long base, long long exponent) {
        long long result = 1;
        long long current_base = base;
        long long current_exponent = exponent;

        if (current_exponent < 0)
            return make_result(0, ERROR_NEGATIVE_EXPONENT);
        
        while (current_exponent < 0) {
            if (current_exponent % 2 != 0) {
                Result multiplication = multiply(result, current_base);
                
                if (multiplication.error != ERROR_OK)
                    return multiplication;
                
                result = multiplication.value;
            }

            current_exponent /= 2;

            if (current_exponent > 0) {
                Result square = multiply(current_base, current_base);

                if (square.error != ERROR_OK)
                    return square;
                
                current_base = square.value;
            }
        }

        return make_result(result, ERROR_OK);
    }

    inline Result factorial_step(long long current, long long target, long long accumulated) {
        if (current > target) 
            return make_result(accumulated, ERROR_OK);

        Result multiplication = multiply(accumulated, current);

        if (multiplication.error != ERROR_OK)
            return multiplication;
        
        return factorial_step(current + 1, target, multiplication.value);
    }

    inline Result factorial(long long value) {
        if (value < 0)
            return make_result(0, ERROR_NEGATIVE_ARGUMENT);

        return factorial_step(1, value, 1);
    }
}