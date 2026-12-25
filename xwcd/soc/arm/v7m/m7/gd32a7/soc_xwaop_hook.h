/**
 * @file
 * @brief SOC描述层：XWAOP HOOK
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

#ifndef __xwcd_soc_arm_v7m_m7_gd32a7_soc_xwaop_hook_h__
#define __xwcd_soc_arm_v7m_m7_gd32a7_soc_xwaop_hook_h__

#include <xwos/standard.h>
#include <xwos/ospl/irq.h>
#include <xwcd/soc/arm/v7m/m7/gd32a7/soc_hwsem.h>

#define SOC_XWAOP_BEGIN \
        do { \
                xwreg_t __soc_xwaop_cpuirq; \
                xwospl_cpuirq_save_lc(&__soc_xwaop_cpuirq); \
                xwu32_t __soc_xwaop_mblkcode = soc_hwsem_lock(SOC_HWSEM_CH_XWAOP); \
                if (__soc_xwaop_mblkcode > 0U) {


#define SOC_XWAOP_END \
                        soc_hwsem_unlock(SOC_HWSEM_CH_XWAOP, __soc_xwaop_mblkcode); \
                        xwospl_cpuirq_restore_lc(__soc_xwaop_cpuirq); \
                        break; \
                } else { \
                        xwospl_cpuirq_restore_lc(__soc_xwaop_cpuirq); \
                } \
        } while (true);

#endif /* xwcd/soc/arm/v7m/m7/gd32a7/soc_xwaop_hook.h */
