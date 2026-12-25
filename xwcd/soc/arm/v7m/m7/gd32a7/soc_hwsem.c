/**
 * @file
 * @brief SOC描述层：HWSEM
 * @author
 * + 隐星曜 (Roy Sun) <xwos@xwos.tech>
 * @copyright
 * + Copyright © 2015 xwos.tech, All Rights Reserved.
 * > Licensed under the Apache License, Version 2.0 (the "License");
 * > you may not use this file except in compliance with the License.
 * > You may obtain a copy of the License at
 * >
 * >         http://www.apache.org/licenses/LICENSE-2.0
 * >
 * > Unless required by applicable law or agreed to in writing, software
 * > distributed under the License is distributed on an "AS IS" BASIS,
 * > WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * > See the License for the specific language governing permissions and
 * > limitations under the License.
 */

#include <xwcd/soc/arm/v7m/m7/gd32a7/soc_hwsem.h>
#include <xwos/ospl/skd.h>

__xwbsp_rodata
const xwu32_t soc_hwsem_mid_tab[] = {
        0x00000E00U, 0x00000700U,
};

__xwbsp_code
xwu32_t soc_hwsem_lock(xwu32_t ch)
{
        xwid_t cpuid;
        xwu32_t mid;
        xwu32_t lkcode;

        cpuid = xwospl_skd_get_cpuid_lc();
        mid = soc_hwsem_mid_tab[cpuid];
        lkcode = soc_hwsem.ctl[ch] & SOC_HWSEM_CTL_MID_MSK;
        if (0U == lkcode) {
                lkcode = mid | SOC_HWSEM_CTL_LOCK;
                soc_hwsem.ctl[ch] = lkcode;
                if ((soc_hwsem.ctl[ch] & SOC_HWSEM_CTL_LKMID_MSK) != lkcode) {
                        lkcode = 0U;
                }
        } else if (mid == lkcode) {
                /* nested lock */
        } else {
                lkcode = 0U;
        }
        return lkcode;
}

__xwbsp_code
void soc_hwsem_unlock(xwu32_t ch, xwu32_t ulkcode)
{
        xwu32_t lkcode;

        lkcode = soc_hwsem.ctl[ch] & SOC_HWSEM_CTL_LKMID_MSK;
        if (lkcode == ulkcode) {
                soc_hwsem.ctl[ch] = ulkcode & SOC_HWSEM_CTL_MID_MSK;
        }
}
