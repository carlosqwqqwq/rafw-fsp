/**
 ****************************************************************************************
 *
 * @file rm_cli_w_lmac_rf_test.h
 *
 * @brief LMAC RF-test primitives shared by rm_cli_w and rm_atcmd_w
 *
 * Copyright (c) 2023-2026 Renesas Electronics. All rights reserved.
 *
 * This software ("Software") is owned by Renesas Electronics.
 *
 * By using this Software you agree that Renesas Electronics retains all
 * intellectual property and proprietary rights in and to this Software and any
 * use, reproduction, disclosure or distribution of the Software without express
 * written permission or a license agreement from Renesas Electronics is
 * strictly prohibited. This Software is solely for use on or in conjunction
 * with Renesas Electronics products.
 *
 * EXCEPT AS OTHERWISE PROVIDED IN A LICENSE AGREEMENT BETWEEN THE PARTIES, THE
 * SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. EXCEPT AS OTHERWISE
 * PROVIDED IN A LICENSE AGREEMENT BETWEEN THE PARTIES, IN NO EVENT SHALL
 * RENESAS ELECTRONICS BE LIABLE FOR ANY DIRECT, SPECIAL, INDIRECT, INCIDENTAL,
 * OR CONSEQUENTIAL DAMAGES, OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF
 * USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER
 * TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE
 * OF THE SOFTWARE.
 *
 ****************************************************************************************
 */

#ifndef RM_CLI_W_LMAC_RF_TEST_H_
#define RM_CLI_W_LMAC_RF_TEST_H_

#include <stdbool.h>
#include "fsp_common_api.h"

/* MAC HW states accepted by lmac_cmd_state_set(). */
#define LMAC_HW_IDLE 0
#define LMAC_HW_DOZE 2
#define LMAC_HW_ACTIVE 3

bool lmac_init(int argc, const char **argv);
bool lmac_start(int argc, const char **argv);
bool cmd_lmac_rftx(int argc, const char **argv);
void rftx_stop();
int cmd_lmac_rftxpkt(int argc, const char ** argv);
bool lmac_rfcw(int argc, const char **argv);
bool lmac_cont_tx_start(int argc, char *argv[]);
bool lmac_cont_tx_stop(int argc, char *argv[]);

/* Read the calibrated temperature code without changing crystal trim.
 * diagnostic=true permits the experimental idle-RF manual-mode release.
 * Returns INVALID_DATA for code 0, IN_USE for active RF without manual CS,
 * or INVALID_MODE when the diagnostic restoration check fails. */
fsp_err_t lmac_chip_temp_read(bool diagnostic, uint32_t * const p_code);

#endif /* RM_CLI_W_LMAC_RF_TEST_H_ */
