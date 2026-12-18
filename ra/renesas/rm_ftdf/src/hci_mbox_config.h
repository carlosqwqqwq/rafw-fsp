/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef HCI_MBOX_CONFIG_H
#define HCI_MBOX_CONFIG_H

/*
 *  Define the distinction between Host/Controller
 */
#define HCI_MAILBOX_HOST

/*
 *  FTDF host does not execute CMAC reset
 */
#define HCI_MBOX_EXECUTES_CMAC_RESET     0

#endif /* HCI_MBOX_CONFIG_H */
