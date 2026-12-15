/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 */

/*! \file menu.h
 *  \brief This file contains the command menu API.
 */
#ifndef __MENUH__
#define __MENUH__

#include "osal.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
*  Module type definitions
******************************************************************************/

/* Function definition for command callback type */
typedef void (*menuCback_t)(uint8_t argc, char *argv[], int argiv[]);

/* Menu command structure */
typedef struct
{
  uint8_t     cmdLen;
  char       *pCmdName;
  menuCback_t cmdCback;
  uint8_t     minParams;
  char       *pHint;
} menuData_t;

/*************************************************************************************************/
/*!
 *  \brief  Initializes the menu module.
 *
 *  \return None.
 */
/*************************************************************************************************/
void MenuInit(void);

/*************************************************************************************************/
/*!
 *  \brief  Sets the commands to be used by the menu processor
 *
 *  \param  numCmds     Number of menu commands
 *  \param  pMenuTable  Pointer to a menuData_t structure containing the menu data.
 *
 *  \return None.
 */
/*************************************************************************************************/
void MenuSetTable(int numCmds, menuData_t *pMenuTable);

/*************************************************************************************************/
/*!
 *  \brief  Pushes a set of commands to be used by the menu processor
 *
 *  \param  numCmds     Number of menu commands
 *  \param  pMenuTable  Pointer to a menuData_t structure containing the menu data.
 *
 *  \return TRUE upon success or FALSE upon failure.
 */
/*************************************************************************************************/
bool_t MenuPushTable(int numCmds, menuData_t *pMenuTable);

/*************************************************************************************************/
/*!
 *  \brief  Pops the top most set of menu commands.
 *
 *  \return TRUE upon success or FALSE upon failure.
 */
/*************************************************************************************************/
bool_t MenuPopTable(void);

/*************************************************************************************************/
/*!
 *  \brief  Enters the menu processor. The menu will be started upon a call to MenuStart(),
 *          typically called after device reset.
 *
 *  \return None.
 */
/*************************************************************************************************/
void MenuProcEnter(void);

/*************************************************************************************************/
/*!
 *  \brief  Displays the command menu and starts the menu processor.
 *
 *  \return None.
 */
/*************************************************************************************************/
void MenuStart(void);

/*************************************************************************************************/
/*!
 *  \brief  Exits the menu processor.
 *
 *  \return None.
 */
/*************************************************************************************************/
void MenuExit(void);

/*************************************************************************************************/
/*!
 *  \brief  Displays the command menu.
 *
 *  \return None.
 */
/*************************************************************************************************/
void MenuHelp(void);

#ifdef __cplusplus
};
#endif

#endif

