/////////////////////////////////////////////////////////////////////////////
/// @file eval.hpp
///
/// @author Daniel Wilczak
/////////////////////////////////////////////////////////////////////////////

// Copyright (C) 2000-2017 by the CAPD Group.
//
// This file constitutes a part of the CAPD library,
// distributed under the terms of the GNU General Public License.
// Consult  http://capd.ii.uj.edu.pl/ for details.

#ifndef CAPD_AUTODIFF_EVAL_HPP
#define CAPD_AUTODIFF_EVAL_HPP

#include <stdexcept>
#include <sstream>

#include "capd/autodiff/DagIndexer.h"
#include "capd/autodiff/EvalAcos.h"
#include "capd/autodiff/EvalAdd.h"
#include "capd/autodiff/EvalAsin.h"
#include "capd/autodiff/EvalAtan.h"
#include "capd/autodiff/EvalDiv.h"
#include "capd/autodiff/EvalExp.h"
#include "capd/autodiff/EvalLog.h"
#include "capd/autodiff/EvalMul.h"
#include "capd/autodiff/EvalNaturalPow.h"
#include "capd/autodiff/EvalHalfIntPow.h"
#include "capd/autodiff/EvalNegIntPow.h"
#include "capd/autodiff/EvalOneMinusSqr.h"
#include "capd/autodiff/EvalPow.h"
#include "capd/autodiff/EvalQuarticPow.h"
#include "capd/autodiff/EvalSinCos.h"
#include "capd/autodiff/EvalSqr.h"
#include "capd/autodiff/EvalSqrt.h"
#include "capd/autodiff/EvalSub.h"
#include "capd/autodiff/EvalThirdPow.h"
#include "capd/autodiff/EvalUnaryMinus.h"

#define CAPD_INLINE inline __attribute__((always_inline))

namespace capd::autodiff{
/// @addtogroup autodiff
/// @{
template<class T>
void Int4ToAbstractNode(const std::vector<MyNode>& node, std::vector<AbstractNode<T>>& out, capd::autodiff::DagIndexer<T>& dag) {
    const JetSize jetSize = dag.timeJetSize();
    T* data = dag.coefficients();

    out.resize(node.size());
    // TODOMAT
    // printf("%zu\n", node.size());
    for (unsigned i = 0; i < node.size(); i += 1) {
        // printf("\t%d = (%d, %d)\n", node[i].result, node[i].left, node[i].right);

        out[i] = {
            .left = data + jetSize * node[i].left,
            .right = data + jetSize * node[i].right,
            .result = data + jetSize * node[i].result,
            .op = node[i].op,
        };
    }
}

#define MULTI_EVAL(MacroName) \
    MacroName(NODE_ADD,Add); \
    MacroName(NODE_CONST_PLUS_VAR,ConstPlusVar); \
    MacroName(NODE_CONST_PLUS_CONST,ConstPlusConst); \
    MacroName(NODE_CONST_PLUS_TIME,ConstPlusTime); \
    MacroName(NODE_CONST_PLUS_FUNTIME,ConstPlusFunTime); \
    MacroName(NODE_TIME_PLUS_VAR,TimePlusVar); \
    MacroName(NODE_TIME_PLUS_FUNTIME,TimePlusFunTime); \
    MacroName(NODE_FUNTIME_PLUS_VAR,FunTimePlusVar); \
    MacroName(NODE_FUNTIME_PLUS_FUNTIME,FunTimePlusFunTime); \
    \
    MacroName(NODE_SUB,Sub); \
    MacroName(NODE_CONST_MINUS_CONST,ConstMinusConst); \
    MacroName(NODE_CONST_MINUS_VAR,ConstMinusVar); \
    MacroName(NODE_CONST_MINUS_TIME,ConstMinusTime); \
    MacroName(NODE_CONST_MINUS_FUNTIME,ConstMinusFunTime); \
    MacroName(NODE_TIME_MINUS_CONST,TimeMinusConst); \
    MacroName(NODE_TIME_MINUS_FUNTIME,TimeMinusFunTime); \
    MacroName(NODE_TIME_MINUS_VAR,TimeMinusVar); \
    MacroName(NODE_FUNTIME_MINUS_CONST,FunTimeMinusConst); \
    MacroName(NODE_FUNTIME_MINUS_TIME,FunTimeMinusTime); \
    MacroName(NODE_FUNTIME_MINUS_FUNTIME,FunTimeMinusFunTime); \
    MacroName(NODE_FUNTIME_MINUS_VAR,FunTimeMinusVar); \
    MacroName(NODE_VAR_MINUS_CONST,VarMinusConst); \
    MacroName(NODE_VAR_MINUS_TIME,VarMinusTime); \
    MacroName(NODE_VAR_MINUS_FUNTIME,VarMinusFunTime); \
    \
    MacroName(NODE_UNARY_MINUS,UnaryMinus); \
    MacroName(NODE_UNARY_MINUS_CONST,UnaryMinusConst); \
    MacroName(NODE_UNARY_MINUS_TIME,UnaryMinusTime); \
    MacroName(NODE_UNARY_MINUS_FUNTIME,UnaryMinusFunTime); \
    \
    MacroName(NODE_MUL,Mul); \
    MacroName(NODE_MUL_CONST_BY_VAR,MulConstByVar); \
    MacroName(NODE_MUL_CONST_BY_CONST,MulConstByConst); \
    MacroName(NODE_MUL_CONST_BY_TIME,MulConstByTime); \
    MacroName(NODE_MUL_CONST_BY_FUNTIME,MulConstByFunTime); \
    MacroName(NODE_MUL_TIME_BY_VAR,MulTimeByVar); \
    MacroName(NODE_MUL_TIME_BY_FUNTIME,MulTimeByFunTime); \
    MacroName(NODE_MUL_FUNTIME_BY_VAR,MulFunTimeByVar); \
    MacroName(NODE_MUL_FUNTIME_BY_FUNTIME,MulFunTimeByFunTime); \
    \
    MacroName(NODE_DIV,Div); \
    MacroName(NODE_DIV_VAR_BY_CONST,DivVarByConst); \
    MacroName(NODE_DIV_VAR_BY_TIME,DivVarByTime); \
    MacroName(NODE_DIV_VAR_BY_FUNTIME,DivVarByFunTime); \
    MacroName(NODE_DIV_TIME_BY_CONST,DivTimeByConst); \
    MacroName(NODE_DIV_FUNTIME_BY_CONST,DivFunTimeByConst); \
    MacroName(NODE_DIV_FUNTIME_BY_TIME,DivFunTimeByTime); \
    MacroName(NODE_DIV_FUNTIME_BY_FUNTIME,DivFunTimeByFunTime); \
    MacroName(NODE_DIV_CONST_BY_CONST,DivConstByConst); \
    \
    MacroName(NODE_SQR,Sqr); \
    MacroName(NODE_SQR_CONST,SqrConst); \
    MacroName(NODE_SQR_TIME,SqrTime); \
    MacroName(NODE_SQR_FUNTIME,SqrFunTime); \
    \
    MacroName(NODE_CUBE,Cube); \
    MacroName(NODE_CUBE_CONST,CubeConst); \
    MacroName(NODE_CUBE_TIME,CubeTime); \
    MacroName(NODE_CUBE_FUNTIME,CubeFunTime); \
    \
    MacroName(NODE_QUARTIC,Quartic); \
    MacroName(NODE_QUARTIC_CONST,QuarticConst); \
    MacroName(NODE_QUARTIC_TIME,QuarticTime); \
    MacroName(NODE_QUARTIC_FUNTIME,QuarticFunTime); \
    \
    MacroName(NODE_SQRT,Sqrt); \
    MacroName(NODE_SQRT_CONST,SqrtConst); \
    MacroName(NODE_SQRT_TIME,SqrtTime); \
    MacroName(NODE_SQRT_FUNTIME,SqrtFunTime); \
    \
    MacroName(NODE_POW,Pow); \
    MacroName(NODE_POW_CONST,PowConst); \
    MacroName(NODE_POW_TIME,PowTime); \
    MacroName(NODE_POW_FUNTIME,PowFunTime); \
    \
    MacroName(NODE_NATURAL_POW_CONST,NaturalPowConst); \
    MacroName(NODE_NATURAL_POW_TIME,NaturalPowTime); \
    \
    MacroName(NODE_NEG_INT_POW,NegIntPow); \
    MacroName(NODE_NEG_INT_POW_CONST,NegIntPowConst); \
    MacroName(NODE_NEG_INT_POW_TIME,NegIntPowTime); \
    MacroName(NODE_NEG_INT_POW_FUNTIME,NegIntPowFunTime); \
    \
    MacroName(NODE_HALF_INT_POW,HalfIntPow); \
    MacroName(NODE_HALF_INT_POW_CONST,HalfIntPowConst); \
    MacroName(NODE_HALF_INT_POW_TIME,HalfIntPowTime); \
    MacroName(NODE_HALF_INT_POW_FUNTIME,HalfIntPowFunTime); \
    \
    MacroName(NODE_EXP,Exp); \
    MacroName(NODE_EXP_CONST,ExpConst); \
    MacroName(NODE_EXP_TIME,ExpTime); \
    MacroName(NODE_EXP_FUNTIME,ExpFunTime); \
    MacroName(NODE_LOG,Log); \
    MacroName(NODE_LOG_CONST,LogConst); \
    MacroName(NODE_LOG_TIME,LogTime); \
    MacroName(NODE_LOG_FUNTIME,LogFunTime); \
    \
    MacroName(NODE_SIN,Sin); \
    MacroName(NODE_SIN_CONST,SinConst); \
    MacroName(NODE_SIN_TIME,SinTime); \
    MacroName(NODE_SIN_FUNTIME,SinFunTime); \
    \
    MacroName(NODE_ONE_MINUS_SQR,OneMinusSqr); \
    MacroName(NODE_ONE_MINUS_SQR_CONST,OneMinusSqrConst); \
    MacroName(NODE_ONE_MINUS_SQR_TIME,OneMinusSqrTime); \
    MacroName(NODE_ONE_MINUS_SQR_FUNTIME,OneMinusSqrFunTime); \
    \
    MacroName(NODE_ATAN,Atan); \
    MacroName(NODE_ATAN_CONST,AtanConst); \
    MacroName(NODE_ATAN_TIME,AtanTime); \
    MacroName(NODE_ATAN_FUNTIME,AtanFunTime); \
    \
    MacroName(NODE_ASIN,Asin); \
    MacroName(NODE_ASIN_CONST,AsinConst); \
    MacroName(NODE_ASIN_TIME,AsinTime); \
    MacroName(NODE_ASIN_FUNTIME,AsinFunTime); \
    \
    MacroName(NODE_ACOS,Acos); \
    MacroName(NODE_ACOS_CONST,AcosConst); \
    MacroName(NODE_ACOS_TIME,AcosTime); \
    MacroName(NODE_ACOS_FUNTIME,AcosFunTime); \

#define CAPD_EVAL_0(OptName, ClassName) case OptName : \
    ClassName::evalC0(node.left, node.right, node.result, coeffNo); \
    break;
#define CAPD_POW_NODE_EVAL_0(OptName, ClassName) case OptName: \
    ClassName::evalC0(node.left, node.right, node.result, dag, coeffNo); \
    break;

template<class T>
CAPD_INLINE void evalC0(const AbstractNode<T> &node, const capd::autodiff::DagIndexer<T> &dag, const int coeffNo) {
    switch (node.op) {
    MULTI_EVAL(CAPD_EVAL_0);
    CAPD_POW_NODE_EVAL_0(NODE_NATURAL_POW, NaturalPow);
    CAPD_POW_NODE_EVAL_0(NODE_NATURAL_POW_FUNTIME, NaturalPowFunTime);
    [[unlikely]] default:
      std::ostringstream out;
      out << "Implementation error! Node no. " << node.op << " is missed in switch-case block in function evaluating DAG.\nPlease report this bug to developers!\n ";
      throw std::logic_error(out.str());
    }
}

#define CAPD_EVAL(OptName, ClassName) case OptName : \
    ClassName::eval(degree, node.left, node.right, node.result, dag, coeffNo); \
    break;

template<class T>
CAPD_INLINE void eval(const AbstractNode<T> &node, const capd::autodiff::DagIndexer<T> &dag, const int degree, const int coeffNo) {
    switch (node.op) {
    MULTI_EVAL(CAPD_EVAL);
    CAPD_EVAL(NODE_NATURAL_POW, NaturalPow);
    CAPD_EVAL(NODE_NATURAL_POW_FUNTIME, NaturalPowFunTime);
    [[unlikely]] default:
      std::ostringstream out;
      out << "Implementation error! Node no. " << node.op << " is missed in switch-case block in function evaluating DAG.\nPlease report this bug to developers!\n ";
      throw std::logic_error(out.str());
    }
}

#define CAPD_EVAL_MASK(OptName, ClassName) case OptName : \
    ClassName::eval(degree, node.left, node.right, MaskIterator<T>(node.result, mask), dag, coeffNo); \
    break;

template<class T>
CAPD_INLINE void eval(const AbstractNode<T> &node, const capd::autodiff::DagIndexer<T> &dag, const int degree, const int coeffNo, const bool *mask) {
    switch (node.op) {
    MULTI_EVAL(CAPD_EVAL_MASK);
    CAPD_EVAL_MASK(NODE_NATURAL_POW, NaturalPow);
    CAPD_EVAL_MASK(NODE_NATURAL_POW_FUNTIME, NaturalPowFunTime);
    default:
      std::ostringstream out;
      out << "Implementation error! Node no. " << node.op << " is missed in switch-case block in function evaluating DAG.\nPlease report this bug to developers!\n ";
      throw std::logic_error(out.str());
    }
}

#define CAPD_EVAL_C0_HOMOGENOUS_POLYNOMIAL(OptName, ClassName) case OptName : \
    ClassName::evalC0HomogenousPolynomial(node.left, node.right, node.result); \
    break;
#define CAPD_NAT_POW_EVAL_C0_HOMOGENOUS_POLYNOMIAL(OptName, ClassName) case OptName : \
    ClassName::evalC0HomogenousPolynomial(node.left, node.right, node.result, dag); \
    break;

template<class T>
CAPD_INLINE void evalC0HomogenousPolynomial(const AbstractNode<T> &node, const capd::autodiff::DagIndexer<T> &dag) {
    switch (node.op) {
    MULTI_EVAL(CAPD_EVAL_C0_HOMOGENOUS_POLYNOMIAL);
    CAPD_NAT_POW_EVAL_C0_HOMOGENOUS_POLYNOMIAL(NODE_NATURAL_POW, NaturalPow);
    CAPD_NAT_POW_EVAL_C0_HOMOGENOUS_POLYNOMIAL(NODE_NATURAL_POW_FUNTIME, NaturalPowFunTime);
    default:
      std::ostringstream out;
      out << "Implementation error! Node no. " << node.op << " is missed in switch-case block in function evaluating DAG.\nPlease report this bug to developers!\n ";
      throw std::logic_error(out.str());
    }
}

#define CAPD_EVAL_HOMOGENOUS_POLYNOMIAL(OptName, ClassName) case OptName : \
    ClassName::evalHomogenousPolynomial(degree, node.left, node.right, node.result, dag, coeffNo); \
    break;

template<class T>
CAPD_INLINE void evalHomogenousPolynomial(const AbstractNode<T> &node, const capd::autodiff::DagIndexer<T> &dag, const int degree, const int coeffNo) {
    switch (node.op) {
    MULTI_EVAL(CAPD_EVAL_HOMOGENOUS_POLYNOMIAL);
    CAPD_EVAL_HOMOGENOUS_POLYNOMIAL(NODE_NATURAL_POW, NaturalPow);
    CAPD_EVAL_HOMOGENOUS_POLYNOMIAL(NODE_NATURAL_POW_FUNTIME, NaturalPowFunTime);
    default:
      std::ostringstream out;
      out << "Implementation error! Node no. " << node.op << " is missed in switch-case block in function evaluating DAG.\nPlease report this bug to developers!\n ";
      throw std::logic_error(out.str());
    }
}

#define CAPD_EVAL_HOMOGENOUS_POLYNOMIAL_VER_2(OptName, ClassName) case OptName : \
    ClassName::evalHomogenousPolynomial(degree, node.left, node.right, MaskIterator<T>(node.result, mask), dag, coeffNo); \
    break;

template<class T>
CAPD_INLINE void evalHomogenousPolynomial(const AbstractNode<T> &node, const capd::autodiff::DagIndexer<T> &dag, const int degree, const int coeffNo, const bool *mask) {
    switch (node.op) {
    MULTI_EVAL(CAPD_EVAL_HOMOGENOUS_POLYNOMIAL_VER_2);
    CAPD_EVAL_HOMOGENOUS_POLYNOMIAL_VER_2(NODE_NATURAL_POW, NaturalPow);
    CAPD_EVAL_HOMOGENOUS_POLYNOMIAL_VER_2(NODE_NATURAL_POW_FUNTIME, NaturalPowFunTime);
    default:
      std::ostringstream out;
      out << "Implementation error! Node no. " << node.op << " is missed in switch-case block in function evaluating DAG.\nPlease report this bug to developers!\n ";
      throw std::logic_error(out.str());
    }
}

///@}
} // namespace capd::autodiff

#endif // CAPD_AUTODIFF_EVAL_HPP
