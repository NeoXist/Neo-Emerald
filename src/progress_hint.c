#include "global.h"
#include "progress_hint.h"

#include "data/progress_hints.h"

const u8 *GetProgressHintText(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(sProgressHints); i++)
    {
        if (!sProgressHints[i].isComplete())
            return sProgressHints[i].hint;
    }

    return sProgressHint_PostGame;
}
