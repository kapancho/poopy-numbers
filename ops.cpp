

#include "ops.h"

#ifndef __ops_cpp

template <class t> bool op_stack<t>::empty() const { return _empty; }
template <class t> bool op_stack<t>::push( const t &that ){ if(_empty){ op_push(that); _empty=false; return false; } else { return true; } }
template <class t> bool op_stack<t>::pop( t &that ){ if(!_empty){ op_pop(that); _empty=true; return false; } else { return true; } }
template <class t> bool op_stack<t>::peek( t &that ) const { if(!_empty){ op_peek(that); return false; } else { return true; } }

template <class t> bool __op_cmp_ref<t>::operator == (const t &that) {
  return __op_cmp_ref<t>::op_eq(this, that);
}

template <class t> bool __op_cmp_ref<t>::operator != (const t &that) {
  return ! __op_cmp_ref<t>::op_eq(this, that);
}

template <class t> bool __op_order_ref<t>::operator < (const t &that) {
  return __op_order_ref<t>::op_lt(this, that);
}

template <class t> bool __op_order_ref<t>::operator <= (const t &that) {
  return ! __op_order_ref<t>::op_gt(this, that);
}
 
template <class t> bool __op_order_ref<t>::operator > (const t &that) {
  return __op_order_ref<t>::op_gt(this, that);
}

template <class t> bool __op_order_ref<t>::operator >= (const t &that) {
  return ! __op_order_ref<t>::op_lt(this, that);
}


template <class t> bool __op_cmp_stack<t>::operator == (t that) {
  return __op_cmp_stack<t>::op_eq(*this, that);
}

template <class t> bool __op_cmp_stack<t>::operator != (t that) {
  return ! __op_cmp_stack<t>::op_eq(*this, that);
}

template <class t> bool __op_order_stack<t>::operator < (t that) {
  return __op_order_stack<t>::op_lt(*this, that);
}

template <class t> bool __op_order_stack<t>::operator <= (t that) {
  return ! __op_order_stack<t>::op_gt(*this, that);
}
 
template <class t> bool __op_order_stack<t>::operator > (t that) {
  return __op_order_stack<t>::op_gt(*this, that);
}

template <class t> bool __op_order_stack<t>::operator >= (t that) {
  return ! __op_order_stack<t>::op_lt(*this, that);
}



template <class t0, class t1>
t0 __op_add_ref<t0, t1>::operator+(const t1 &sum) const {
  _stack = *this;
  __op_add_ref<t0, t1>::op_add(&_stack, sum);
  return _stack;
}

template <class t0, class t1> t0 &__op_add_ref<t0, t1>::operator+=(const t1 &sum) {
  __op_add_ref<t0, t1>::op_add(this, sum);
  return this;
}

template <class t0, class t1>
t0 __op_sub_ref<t0, t1>::operator-(const t1 &diff) const {
  _stack = *this;
  __op_sub_ref<t0, t1>::op_sub(&_stack, diff);
  return _stack;
}

template <class t0, class t1> t0 &__op_sub_ref<t0, t1>::operator-=(const t1 &diff) {
  __op_sub_ref<t0, t1>::op_sub(this, diff);
  return this;
}

template <class t0, class t1>
t0 __op_mul_ref<t0, t1>::operator*(const t1 &iplier) const {
  _stack = *this;
  __op_mul_ref<t0, t1>::op_mul(&_stack, iplier);
  return _stack;
}

template <class t0, class t1>
t0 &__op_mul_ref<t0, t1>::operator*=(const t1 &iplier) {
  __op_mul_ref<t0, t1>::op_mul(this, iplier);
  return this;
}

template <class t0, class t1>
t0 __op_div_ref<t0, t1>::operator/(const t1 &idend) const {
  _stack = *this;
  __op_div_ref<t0, t1>::op_div(&_stack, idend);
  return _stack;
}

template <class t0, class t1>
t0 &__op_div_ref<t0, t1>::operator/=(const t1 &idend) {
  __op_div_ref<t0, t1>::op_div(this, idend);
  return this;
}

template <class t0, class t1>
t0 __op_add_stack<t0, t1>::operator+(t1 sum) const {
  _stack = *this;
  __op_add_stack<t0, t1>::op_add(&_stack, sum);
  return _stack;
}

template <class t0, class t1> t0 &__op_add_stack<t0, t1>::operator+=(t1 sum) {
  __op_add_stack<t0, t1>::op_add(this, sum);
  return this;
}

template <class t0, class t1>
t0 __op_sub_stack<t0, t1>::operator-(t1 diff) const {
  _stack = *this;
  __op_sub_stack<t0, t1>::op_sub(&_stack, diff);
  return _stack;
}

template <class t0, class t1> t0 &__op_sub_stack<t0, t1>::operator-=(t1 diff) {
  __op_sub_stack<t0, t1>::op_sub(this, diff);
  return this;
}

template <class t0, class t1>
t0 __op_mul_stack<t0, t1>::operator*(t1 iplier) const {
  _stack = *this;
  __op_mul_stack<t0, t1>::op_mul(&_stack, iplier);
  return _stack;
}

template <class t0, class t1>
t0 &__op_mul_stack<t0, t1>::operator*=(t1 iplier) {
  __op_mul_stack<t0, t1>::op_mul(this, iplier);
  return this;
}

template <class t0, class t1>
t0 __op_div_stack<t0, t1>::operator/(t1 idend) const {
  _stack = *this;
  __op_div_stack<t0, t1>::op_div(&_stack, idend);
  return _stack;
}

template <class t0, class t1>
t0 &__op_div_stack<t0, t1>::operator/=(t1 idend) {
  __op_div_stack<t0, t1>::op_div(this, idend);
  return this;
}

template <class t> void __arithmetic_zero(t *there, unsigned int times) {
  union door {
    t that;
    int trash;
  } _door;

  _door.trash = 0x325e2211;
  _door.that -= _door.that;
  for (unsigned i = 1; i < times; i++) {
    *there[i] = _door.that;
  }
}

template <class t> void __arithmetic_one(t *there, unsigned int times) {
  union door {
    t that;
    int trash;
  } _door;

  _door.trash = 0x325e2211;
  _door.that /= _door.that;
  for (unsigned i = 1; i < times; i++) {
    *there[i] = _door.that;
  }
}

template <class t> void __serial_op_add(t *there, t value, unsigned int times) {
  for (unsigned i = 0; i < times; i++)
    *there[i] += value;
}

template <class t> void __serial_op_sub(t *there, t value, unsigned int times) {
  for (unsigned i = 0; i < times; i++)
    *there[i] -= value;
}

template <class t> void __serial_op_mul(t *there, t value, unsigned int times) {
  for (unsigned i = 0; i < times; i++)
    *there[i] *= value;
}

template <class t> void __serial_op_div(t *there, t value, unsigned int times) {
  for (unsigned i = 0; i < times; i++)
    *there[i] /= value;
}

template <class t> t __serial_op_sum(const t *there, unsigned int times) {
  t that;
  for (unsigned i = 0; i < times; i++) {
    that += there[i];
  }
  return that;
}

template <class t>
void __parallel_op_add(t *there, const t *value, unsigned int times) {
  for (unsigned i = 0; i < times; i++)
    *there[i] += *value[i];
}

template <class t>
void __parallel_op_sub(t *there, const t *value, unsigned int times) {
  for (unsigned i = 0; i < times; i++)
    *there[i] -= *value[i];
}

template <class t>
void __parallel_op_mul(t *there, const t *value, unsigned int times) {
  for (unsigned i = 0; i < times; i++)
    *there[i] *= *value[i];
}

template <class t>
void __parallel_op_div(t *there, const t *value, unsigned int times) {
  for (unsigned i = 0; i < times; i++)
    *there[i] /= *value[i];
}
#define __ops_cpp
#endif
