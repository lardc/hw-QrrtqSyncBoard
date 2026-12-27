// -----------------------------------------
// Constraints for tunable parameters
// ----------------------------------------

#ifndef __CONSTRAINTS_H
#define __CONSTRAINTS_H

// Include
#include "stdinc.h"
//
#include "DataTable.h"
#include "Global.h"

// Types
//
typedef struct __TableItemConstraint
{
	Int16U Min;
	Int16U Max;
	Int16U Default;
} TableItemConstraint;

// Restrictions
//

#define MAX_GATE_DRV_TURN_ON_DELAY	500		// in us

#define MAX_FCROVU_TRIG_OFFSET		500		// in us x10

#define LONG_TIMEOUT_MIN			10		// in s
#define LONG_TIMEOUT_MAX			1000
#define LONG_TIMEOUT_DEF			180

// in us
#define MAX_TQ_OFFSET				15

#define TQ_SINGLE_PULSE_MIN			3
#define TQ_SINGLE_PULSE_MAX			1000
#define TQ_SINGLE_PULSE_DEF			100

// DCU/RCU
//

#define DCU_I_RISE_RATE_MAX			300		// in A/us x100
#define DCU_I_RISE_RATE_DEF			66		// in A/us x100

#define DIRECT_CURRENT_MIN			100		// in A
#define DIRECT_CURRENT_DEF			300		// in A

#define SCOPE_IRR_LOW_AMPL_MIN		10		// in A
#define SCOPE_IRR_LOW_AMPL_MAX		300		// in A
#define SCOPE_IRR_LOW_AMPL_DEF		75		// in A

#define IDC_PULSE_WIDTH_MIN			100		// in us
#define IDC_PULSE_WIDTH_MAX			5000	// in us
#define IDC_PULSE_WIDTH_DEF			2000	// in us

#define IRR_MIN_MAX					3300	// in A
#define RCU_CALIBRATION_TIME_MAX	3300	// in us

#define REVERSE_RATE_MIN			0		// номер скорости спада 0…10
#define REVERSE_RATE_MAX			10		// номер скорости спада 0…10
#define REVERSE_RATE_DEF			4		// номер скорости спада 0…10

//
// FCROVU
//
#define OS_VOLATGE_MIN				400		// in V
#define OS_VOLATGE_MAX				4400	// in V
#define OS_VOLATGE_DEF				500		// in V

#define OSV_RATE_MIN				20		// in V/us
#define OSV_RATE_MAX				200		// in V/us
#define OSV_RATE_DEF				50		// in V/us

#define OSV_CURRENT_MIN				0		// in A
#define OSV_CURRENT_MAX				1600	// in A
#define OSV_CURRENT_DEF				0       // in A

// CSU
//
#define CSU_VOLTAGE_MIN				500		// in V x10
#define CSU_VOLTAGE_MAX				1000	// in V x10
#define CSU_VOLTAGE_DEF				900 	// in V x10

#define CSU_VOLTAGE_HYST_MIN		1		// in V x10
#define CSU_VOLTAGE_HYST_MAX		50		// in V x10
#define CSU_VOLTAGE_HYST_DEF		5		// in V x10
//

#define PULSE_TO_PULSE_DEF          5000    // in ms

// Variables
//
extern const TableItemConstraint NVConstraint[DATA_TABLE_NV_SIZE];
extern const TableItemConstraint VConstraint[DATA_TABLE_WP_START - DATA_TABLE_WR_START];

#endif // __CONSTRAINTS_H
