/**
 ******************************************************************************
 * @file  cpa_my_sample_user.c
 *
 *****************************************************************************/

#include "cpa_sample_utils.h"
#include "icp_sal_user.h"

extern CpaStatus mySample(void);

int gDebugParam = 1;

int main(int argc, const char **argv)
{
    CpaStatus stat = CPA_STATUS_SUCCESS;

    if (argc > 1)
    {
        gDebugParam = atoi(argv[1]);
    }

    PRINT_DBG("Starting My Test Sample Code App ...\n");

    stat = qaeMemInit();
    if (CPA_STATUS_SUCCESS != stat)
    {
        PRINT_ERR("Failed to initialise memory driver\n");
        return (int)stat;
    }

    stat = icp_sal_userStartMultiProcess("SSL", CPA_FALSE);
    if (CPA_STATUS_SUCCESS != stat)
    {
        PRINT_ERR("Failed to start user process SSL\n");
        qaeMemDestroy();
        return (int)stat;
    }

    stat = mySample();
    if (CPA_STATUS_SUCCESS != stat)
    {
        PRINT_ERR("\nMy Test Sample Code App failed\n");
    }
    else
    {
        PRINT_DBG("\nMy Test Sample Code App finished\n");
    }

    icp_sal_userStop();
    qaeMemDestroy();

    return (int)stat;
}
