// Header
#include "Common.h"

// Includes
#include "HighLevelInterface.h"
#include "DataTable.h"
#include "DeviceObjectDictionary.h"
#include "Controller.h"

// Forward functions
void CMN_WaitNodesReadyX(Int64U TimeCounter, Int64U Timeout, volatile ExternalDeviceState *FullStateStorage,
		volatile LogicState *CurrentLogicState, Boolean NodesConfig, Int16U Fault, LogicState NewState, Boolean MuteFCROVU);

// Functions
//
Boolean CMN_UpdateNodeState(Int16U NodeIDReg, volatile DeviceStateEntity *DevEntity)
{
	if(!DevEntity->Emulate)
	{
		Int16U Register;
		if(HLI_CAN_Read16(DataTable[NodeIDReg], COMM_REG_DEV_STATE, &Register))
			DevEntity->State = Register;
		else
			return FALSE;
	}
	
	return TRUE;
}
//-----------------------------

void CMN_ResetNodeFault(Int16U NodeIDReg, volatile DeviceStateEntity *DevEntity, volatile LogicState *CurrentLogicState,
		LogicState NextLogicState)
{
	if(!DevEntity->Emulate && DevEntity->State == CDS_Fault)
	{
		if(HLI_CAN_CallAction(DataTable[NodeIDReg], COMM_ACT_FAULT_CLEAR))
			*CurrentLogicState = NextLogicState;
	}
	else
		*CurrentLogicState = NextLogicState;
}
//-----------------------------

void CMN_NodePowerOn(Int16U NodeIDReg, volatile DeviceStateEntity *DevEntity,
		volatile LogicState *CurrentLogicState, Int16U FaultCode, LogicState NextLogicState)
{
	if(!DevEntity->Emulate)
	{
		switch(DevEntity->State)
		{
			case CDS_None:
				if(HLI_CAN_CallAction(DataTable[NodeIDReg], COMM_ACT_ENABLE_POWER))
					*CurrentLogicState = NextLogicState;
				break;

			case CDS_Ready:
				if(HLI_CAN_CallAction(DataTable[NodeIDReg], COMM_ACT_DISABLE_POWER))
					if(HLI_CAN_CallAction(DataTable[NodeIDReg], COMM_ACT_ENABLE_POWER))
						*CurrentLogicState = NextLogicState;
				break;

			case CDS_Fault:
				if(HLI_CAN_CallAction(DataTable[NodeIDReg], COMM_ACT_FAULT_CLEAR))
					if(HLI_CAN_CallAction(DataTable[NodeIDReg], COMM_ACT_ENABLE_POWER))
						*CurrentLogicState = NextLogicState;
				break;

			case CDS_Disabled:
				*CurrentLogicState = LS_Error;
				CONTROL_SwitchToFault(FaultCode, FAULTEX_PON_WRONG_STATE);
				break;
		}
	}
	else
		*CurrentLogicState = NextLogicState;
}
//-----------------------------

void CMN_NodePowerOff(Int16U NodeIDReg, volatile DeviceStateEntity *DevEntity,
		volatile LogicState *CurrentLogicState, Int16U FaultCode, LogicState NextLogicState)
{
	if(!DevEntity->Emulate)
	{
		switch(DevEntity->State)
		{
			case CDS_None:
				break;

			case CDS_Ready:
				if(HLI_CAN_CallAction(DataTable[NodeIDReg], COMM_ACT_DISABLE_POWER))
					*CurrentLogicState = NextLogicState;
				break;

			default:
				*CurrentLogicState = LS_Error;
				CONTROL_SwitchToFault(FaultCode, FAULTEX_POFF_WRONG_STATE);
				break;
		}
	}
	else
		*CurrentLogicState = NextLogicState;
}
//-----------------------------

static Boolean CMN_WriteRCUCorrections(Int16U NodeID, const DRCUConfig *Config)
{
	return HLI_CAN_Write16(NodeID, DRCU_REG_I_TO_V_INTPS_EXT_OFFSET, Config->V_Offset) &&
			HLI_CAN_Write16(NodeID, DRCU_REG_I_TO_V_INTPS_EXT_K, Config->V_K) &&
			HLI_CAN_Write16(NodeID, DRCU_REG_I_TO_V_INTPS_EXT_K2, Config->V_K2) &&
			HLI_CAN_Write16(NodeID, DRCU_REG_CTRL_EXT_OFFSET, Config->I_Ctrl_Offset) &&
			HLI_CAN_Write16(NodeID, DRCU_REG_CTRL_EXT_K, Config->I_Ctrl_K);
}
// ----------------------------------------

void CMN_ConfigDRCU(Int16U NodeIDReg, volatile DeviceStateEntity *DevEntity, pDRCUConfig Config,
		volatile LogicState *CurrentLogicState, LogicState NextLogicState,
		Int64U TimeCounter, Int64U Timeout, Int16U Fault)
{
	if(!DevEntity->Emulate)
	{
		switch(DevEntity->State)
		{
			case DRCU_DS_ConfigReady:
				*CurrentLogicState = NextLogicState;
				break;

			case CDS_Ready:
				if(HLI_CAN_Write16(DataTable[NodeIDReg], DRCU_REG_I_MAX_VALUE, Config->Current) &&
						HLI_CAN_Write16(DataTable[NodeIDReg], DRCU_REG_I_RATE_INDEX, Config->CurrentRateNum) &&
						(NodeIDReg != REG_RCU_NODE_ID || CMN_WriteRCUCorrections(DataTable[NodeIDReg], Config)) &&
						HLI_CAN_CallAction(DataTable[NodeIDReg], DCRU_ACT_CONFIG))
					*CurrentLogicState = NextLogicState;
				break;

			default:
				if(TimeCounter >= Timeout)
				{
					CONTROL_SwitchToFault(Fault, FAULTEX_CFG_TIMEOUT);
					*CurrentLogicState = LS_Error;
				}
				break;
		}
	}
	else
		*CurrentLogicState = NextLogicState;
}
//-----------------------------

void CMN_WaitNodesReadyPowerOn(Int64U TimeCounter, Int64U Timeout, volatile ExternalDeviceState *FullStateStorage,
		volatile LogicState *CurrentLogicState)
{
	CMN_WaitNodesReadyX(TimeCounter, Timeout, FullStateStorage, CurrentLogicState, FALSE, FAULTEX_PON_TIMEOUT, LS_None, FALSE);
}
//-----------------------------

void CMN_WaitNodesReadyPreConfig(Int64U TimeCounter, Int64U Timeout, volatile ExternalDeviceState *FullStateStorage,
		volatile LogicState *CurrentLogicState, LogicState NewState)
{
	CMN_WaitNodesReadyX(TimeCounter, Timeout, FullStateStorage, CurrentLogicState, FALSE, FAULTEX_PRECFG_TIMEOUT, NewState, FALSE);
}
//-----------------------------

void CMN_WaitNodesReadyConfig(Int64U TimeCounter, Int64U Timeout, volatile ExternalDeviceState *FullStateStorage,
		volatile LogicState *CurrentLogicState, Boolean MuteFCROVU)
{
	CMN_WaitNodesReadyX(TimeCounter, Timeout, FullStateStorage, CurrentLogicState, TRUE, FAULTEX_CFG_TIMEOUT, LS_None, MuteFCROVU);
}
//-----------------------------

void CMN_WaitNodesReadyX(Int64U TimeCounter, Int64U Timeout, volatile ExternalDeviceState *FullStateStorage,
		volatile LogicState *CurrentLogicState, Boolean NodesConfig, Int16U Fault, LogicState NewState, Boolean MuteFCROVU)
{
	Int16U DRCUWaitState, ScopeWaitState, FCROVUWaitState;

	if(NodesConfig)
	{
		FCROVUWaitState = MuteFCROVU ? CDS_Ready : CDS_ConfigReady;
		DRCUWaitState = DRCU_DS_ConfigReady;
		ScopeWaitState = CDS_InProcess;
	}
	else
	{
		FCROVUWaitState = CDS_Ready;
		DRCUWaitState = CDS_Ready;
		ScopeWaitState = CDS_None;
	}

	Boolean ReadyCROVU	= FullStateStorage->CROVU.Emulate || (FullStateStorage->CROVU.State == CDS_Ready);
	Boolean ReadyFCROVU	= FullStateStorage->FCROVU.Emulate || (FullStateStorage->FCROVU.State == FCROVUWaitState);
	Boolean ReadyDCU	= FullStateStorage->DCU.Emulate || (FullStateStorage->DCU.State == DRCUWaitState);
	Boolean ReadyRCU	= FullStateStorage->RCU.Emulate || (FullStateStorage->RCU.State == DRCUWaitState);
	Boolean ReadySCOPE	= FullStateStorage->SCOPE.Emulate || (FullStateStorage->SCOPE.State == ScopeWaitState);

	if(*CurrentLogicState != NewState && *CurrentLogicState != LS_Error)
	{
		if(Timeout > TimeCounter)
		{
			if(ReadyCROVU && ReadyFCROVU && ReadySCOPE &&
					ReadyDCU && ReadyRCU)
			{
				*CurrentLogicState = NewState;
			}
		}
		else
		{
			HLI_RS232_CallAction(ACT_SCOPE_STOP_TEST);
			if(!ReadyCROVU)
			{
				CONTROL_SwitchToFault(FAULT_LOGIC_CROVU, Fault);
			}
			else if(!ReadyFCROVU)
			{
				CONTROL_SwitchToFault(FAULT_LOGIC_FCROVU, Fault);
			}
			else if(!ReadyDCU)
			{
				CONTROL_SwitchToFault(FAULT_LOGIC_DCU, Fault);
			}
			else if(!ReadyRCU)
			{
				CONTROL_SwitchToFault(FAULT_LOGIC_RCU, Fault);
			}
			else if(!ReadySCOPE)
			{
				CONTROL_SwitchToFault(FAULT_LOGIC_SCOPE, Fault);
			}
			else
				CONTROL_SwitchToFault(FAULT_LOGIC_GENERAL, Fault);

			*CurrentLogicState = LS_Error;
		}
	}
}
//-----------------------------
