/////////////////////////////////////////////////////////////////////////////
/// @file NodeType.h
///
/// @author Daniel Wilczak
/////////////////////////////////////////////////////////////////////////////

// Copyright (C) 2000-2017 by the CAPD Group.
//
// This file constitutes a part of the CAPD library,
// distributed under the terms of the GNU General Public License.
// Consult  http://capd.ii.uj.edu.pl/ for details.

#ifndef CAPD_AUTODIFF_NODETYPE_H
#define CAPD_AUTODIFF_NODETYPE_H

#include <vector>
#include "capd/basicalg/Math.h"
#include "capd/autodiff/DagIndexer.h"
#include "capd/vectalg/Multiindex.h"

namespace capd{
namespace autodiff{
/// @addtogroup autodiff
/// @{

template<class T>
struct MaskIterator{
  MaskIterator(T* data, const bool* mask) : data(data), mask(mask){}
  void operator++() { ++data; ++mask; }
  void operator++(int) { ++data; ++mask; }
  const T& operator*() const { return *data; }
  T& operator*() { return *data; }
  const T& operator[](unsigned j) const { return data[j]; }
  T& operator[](unsigned j) { return data[j]; }
  void operator+=(unsigned j) { data+=j; mask+=j; }
  MaskIterator operator+(int j) const { return MaskIterator(data+j,mask+j); }

  T* data;
  const bool* mask;
};

template<class T>
inline bool getMask(MaskIterator<T> i){
  return *(i.mask);
}

template<class T>
inline bool getMask(MaskIterator<T> i, unsigned j){
  return i.mask[j];
}

template<class T>
inline bool getMask(T*) { return true; }

template<class T>
inline bool getMask(T*, unsigned) { return true; }

// ANY change in NodeType MUST be synchronized with an array of functions file eval.hpp
enum NodeType {
// ---------------------- VARS, PARAMS, CONST and COS ----------------
    NODE_NULL,
    NODE_CONST,
    NODE_TIME,
    NODE_PARAM,
    NODE_VAR,
    NODE_COS,
// ------------------ ADD -------------------------------
    NODE_ADD                      , // f(x,y,..)+g(x,y,..)
    NODE_CONST_PLUS_VAR           , // const + f(x,y,..)
    NODE_CONST_PLUS_CONST         , // const1 + const2
    NODE_CONST_PLUS_TIME          , // const + time
    NODE_CONST_PLUS_FUNTIME       , // const + f(time)
    NODE_TIME_PLUS_VAR            , // time + f(x,y,..)
    NODE_TIME_PLUS_FUNTIME        , // time + f(time)
    NODE_FUNTIME_PLUS_VAR         , // f(time) + g(x,y,...)
    NODE_FUNTIME_PLUS_FUNTIME     , // f(time) + g(time)
// ------------------ SUB -------------------------------
    NODE_SUB,
    NODE_CONST_MINUS_CONST,
    NODE_CONST_MINUS_VAR,
    NODE_CONST_MINUS_TIME,
    NODE_CONST_MINUS_FUNTIME,
    NODE_TIME_MINUS_CONST,
    NODE_TIME_MINUS_FUNTIME,
    NODE_TIME_MINUS_VAR,
    NODE_FUNTIME_MINUS_CONST,
    NODE_FUNTIME_MINUS_TIME,
    NODE_FUNTIME_MINUS_FUNTIME,
    NODE_FUNTIME_MINUS_VAR,
    NODE_VAR_MINUS_CONST,
    NODE_VAR_MINUS_TIME,
    NODE_VAR_MINUS_FUNTIME,
// -------------- UNARY MINUS ---------------------------
    NODE_UNARY_MINUS,
    NODE_UNARY_MINUS_CONST,
    NODE_UNARY_MINUS_TIME,
    NODE_UNARY_MINUS_FUNTIME,
// ------------------- MUL ------------------------------
    NODE_MUL                       , // f(x,y,..)*g(x,y,..)
    NODE_MUL_CONST_BY_VAR          , // const*f(x,y,...)
    NODE_MUL_CONST_BY_CONST        , // const1*const2
    NODE_MUL_CONST_BY_TIME         , // const*t
    NODE_MUL_CONST_BY_FUNTIME      , // const*f(t)
    NODE_MUL_TIME_BY_VAR           , // t*f(x,y,...)
    NODE_MUL_TIME_BY_FUNTIME       , // t*f(t)
    NODE_MUL_FUNTIME_BY_VAR        , // f(t)*g(x,y,.....)
    NODE_MUL_FUNTIME_BY_FUNTIME    , // f(t)*g(t)
// ------------------- DIV ------------------------------
    NODE_DIV                       , // Division of type const/var cannot be significantly improved.
    NODE_DIV_VAR_BY_CONST          , // Formulae for var/var and const/var differ by only one subtraction.
    NODE_DIV_VAR_BY_TIME           , // The formula depends mainly on the result and the denominator.
    NODE_DIV_VAR_BY_FUNTIME        , // Thus we define special nodes for these cases when denominator is simpler.
    NODE_DIV_TIME_BY_CONST         , // cases TIME_BY_FUNTIME and TIME_BY_VAR are covered by FUNTIME_BY_FUNTIME and FUNTIME_BY_VAR, respectively.
    NODE_DIV_FUNTIME_BY_CONST      ,
    NODE_DIV_FUNTIME_BY_TIME       ,
    NODE_DIV_FUNTIME_BY_FUNTIME    ,
    NODE_DIV_CONST_BY_CONST        ,
// --------------- SQUARE AND SQUARE ROOT--------------------
    NODE_SQR                       ,
    NODE_SQR_CONST                 ,
    NODE_SQR_TIME                  ,
    NODE_SQR_FUNTIME               ,
    NODE_SQRT                      ,
    NODE_SQRT_CONST                ,
    NODE_SQRT_TIME                 ,
    NODE_SQRT_FUNTIME              ,
// ------------------- VARIOUS POWERS -----------------------
    NODE_POW                         , // general power, exponent can be negative or an interval
    NODE_POW_CONST                   ,
    NODE_POW_TIME                    ,
    NODE_POW_FUNTIME                 ,
    NODE_NATURAL_POW                 ,  // exponent is a natural number
    NODE_NATURAL_POW_CONST           ,  // exponent is a natural number
    NODE_NATURAL_POW_TIME            ,  // exponent is a natural number
    NODE_NATURAL_POW_FUNTIME         ,  // exponent is a natural number
    NODE_NEG_INT_POW                 ,  // exponent is a negative integer
    NODE_NEG_INT_POW_CONST           ,  // exponent is a negative integer
    NODE_NEG_INT_POW_TIME            ,  // exponent is a negative integer
    NODE_NEG_INT_POW_FUNTIME         ,  // exponent is a negative integer
    NODE_HALF_INT_POW                ,  // exponent is of the form N/2, where N is an integer (positive or negative)
    NODE_HALF_INT_POW_CONST          ,  // exponent is of the form N/2
    NODE_HALF_INT_POW_TIME           ,  // exponent is of the form N/2
    NODE_HALF_INT_POW_FUNTIME        ,  // exponent is of the form N/2
    NODE_CUBE                        ,
    NODE_CUBE_CONST                  ,
    NODE_CUBE_TIME                   ,
    NODE_CUBE_FUNTIME                ,
    NODE_QUARTIC                     ,
    NODE_QUARTIC_CONST               ,
    NODE_QUARTIC_TIME                ,
    NODE_QUARTIC_FUNTIME             ,
//  -------------------- EXP LOG ----------------------------
    NODE_EXP                        ,
    NODE_EXP_CONST                  ,
    NODE_EXP_TIME                   ,
    NODE_EXP_FUNTIME                ,
    NODE_LOG                        ,
    NODE_LOG_CONST                  ,
    NODE_LOG_TIME                   ,
    NODE_LOG_FUNTIME                ,
//  ------------------- SIN -----------------------------
    NODE_SIN                        ,
    NODE_SIN_CONST                  ,
    NODE_SIN_TIME                   ,
    NODE_SIN_FUNTIME                ,
//  ------------------- ATAN -----------------------------
    NODE_ATAN,
    NODE_ATAN_CONST,
    NODE_ATAN_TIME,
    NODE_ATAN_FUNTIME,
//  ------------------- ASIN -----------------------------
    NODE_ONE_MINUS_SQR,
    NODE_ONE_MINUS_SQR_CONST,
    NODE_ONE_MINUS_SQR_TIME,
    NODE_ONE_MINUS_SQR_FUNTIME,
    NODE_ASIN,
    NODE_ASIN_CONST,
    NODE_ASIN_TIME,
    NODE_ASIN_FUNTIME,
    NODE_ACOS,
    NODE_ACOS_CONST,
    NODE_ACOS_TIME,
    NODE_ACOS_FUNTIME,
  };

struct Int4{
  int left, right, result, op;
  Int4(int _left, int _right, int _result, int _op)
    : left(_left), right(_right), result(_result), op(_op)
  {}
};

struct Node : public Int4{
  double val;
  bool isConst;
  bool isTimeDependentOnly;
  static std::vector<Node>* dag;
  Node(int left, int right, int result, int op)
    : Int4(left,right,result,op),
      val(0.0), isConst(false), isTimeDependentOnly(false)
  {}

  explicit Node(double val)
    : Int4(NODE_NULL,NODE_NULL,dag->size(),NODE_CONST),
      val(val), isConst(true),isTimeDependentOnly(false)
  {
    dag->push_back(*this);
  }

  Node()
    : Int4(NODE_NULL,NODE_NULL,0,NODE_NULL),
      val(0.), isConst(false),isTimeDependentOnly(false)
  {}
};

Node operator+(const Node& x, const Node& y);
Node operator+(const Node& x, double y);
Node operator+(double x, const Node& y);

Node operator-(const Node& x, const Node& y);
Node operator-(const Node& x, double y);
Node operator-(double x, const Node& y);

Node operator-(const Node& x);

Node operator*(const Node& x, const Node& y);
Node operator*(const Node& x, double y);
Node operator*(double x, const Node& y);

Node operator/(const Node& x, const Node& y);
Node operator/(const Node& x, double y);
Node operator/(double x, const Node& y);

Node operator^(const Node& x, double);

Node& operator+=(Node& x, const Node& y);
Node& operator+=(Node& x, double y);

Node& operator-=(Node& x, const Node& y);
Node& operator-=(Node& x, double y);

Node& operator*=(Node& x, const Node& y);
Node& operator*=(Node& x, double y);

Node& operator/=(Node& x, const Node& y);
Node& operator/=(Node& x, double y);

template<class T>
struct AbstractNode{
  T* left;
  T* right;
  T* result;
  int op;
};

typedef Int4 MyNode;
/// @}
}} // namespace capd::autodiff

capd::autodiff::Node sqr(const capd::autodiff::Node&);
capd::autodiff::Node sqrt(const capd::autodiff::Node&);
capd::autodiff::Node exp(const capd::autodiff::Node&);
capd::autodiff::Node log(const capd::autodiff::Node&);
capd::autodiff::Node sin(const capd::autodiff::Node&);
capd::autodiff::Node cos(const capd::autodiff::Node&);
capd::autodiff::Node atan(const capd::autodiff::Node&);
capd::autodiff::Node asin(const capd::autodiff::Node&);
capd::autodiff::Node acos(const capd::autodiff::Node&);

#endif // CAPD_AUTODIFF_NODETYPE_H
