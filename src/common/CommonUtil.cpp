#include "CommonUtil.h"

namespace CommonUtil
{
    bool Input2F32(F32* pValue, const QString &input)
    {
        bool ret = FALSE;
        *pValue = input.toFloat(&ret);
        if(!ret)
        {
            *pValue = 0;
        }
        return ret;
    }

    bool Input2U32(U32* pValue, const QString &input)
    {
        bool ret = FALSE;
        if(!input.isEmpty())
        {
            *pValue = input.toUInt(&ret);
        }
        return ret;
    }
}
