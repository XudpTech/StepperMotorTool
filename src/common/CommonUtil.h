/*****************************************************************
*****************************************************************/
#ifndef    __COMMONUTIL_H
#define    __COMMONUTIL_H

#include "CommonType.h"
#include <QString>


// 得到指定地址上的一个字节或字
#define  Mem_B( x )             ( *( (U8 *) (x) ) )
#define  Mem_W( x )             ( *( (U16 *) (x) ) )

// 求最大值和最小值
#define  Max( x, y )            ( ((x) > (y)) ? (x) : (y) )
#define  Min( x, y )            ( ((x) < (y)) ? (x) : (y) )

// x除以y后上取整
#define  IntCeil( x, y )        ( (x) % (y) == 0 ? ((x) / (y)) : ((x) / (y) + 1) )

// 得到一个field在结构体(struct)中的偏移量
#define  FOffset( type, field ) ( (U32) &(( type *) 0)->field )

// 得到一个结构体中field所占用的字节数
#define  FSize( type, field )   sizeof( ((type *) 0)->field )

// 得到一个变量的地址（word宽度）
#define  B_Ptr(var)             ((U8 *)  (void *) &(var))
#define  W_Ptr(var)             ((U16 *) (void *) &(var))

// 得到一个字的高位和低位字节
#define  Word_L(n)              ((U8) (((U16)(n)) & 255))
#define  Word_H(n)              ((U8) (((U16)(n)) >> 8))
#define  MakeWord(L, H)         ((U16)(((U8)(((U16)(L)) & 0xff)) | ((U16)((U8)(((U16)(H)) & 0xff))) << 8))

// 返回数组元素的个数
#define  ArraySize(a)           (sizeof (a) / sizeof (a[0]))

// 位操作
#define  IsValidBit(dat, n)	    ((dat & (1 << (n))) ? 1 : 0)
#define  SetBit(dat, n)         (dat |= (1 << (n)))
#define  ClrBit(dat, n)         (dat &= ~(1 << (n)))

// 定义同或和异或操作
#ifndef XOR
#define XOR(a, b)           ((!(a) && (b)) || ((a) && (!b)))
#endif

#ifndef XNOR
#define XNOR(a, b)          ((!(a) && !(b)) || ((a) && (b)))
#endif

namespace CommonUtil
{
    bool Input2F32(F32* pValue, const QString &input);

    bool Input2U32(U32* pValue, const QString &input);
}

#endif
