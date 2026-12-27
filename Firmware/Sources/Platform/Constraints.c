// -----------------------------------------
// Constraints for tunable parameters
// ----------------------------------------

// Header
#include "Constraints.h"
#include "DeviceObjectDictionary.h"

#define NO		0	// equal to FALSE
#define YES		1	// equal to TRUE

// Constants
//
const TableItemConstraint NVConstraint[DATA_TABLE_NV_SIZE] =
                                       {
                                    		   {NO, YES, NO},															// 0
                                    		   {NO, YES, NO},															// 1
                                    		   {NO, YES, NO},															// 2
											   {0, 0, 0},																// 3
											   {0, 0, 0},																// 4
											   {NO, YES, NO},															// 5
											   {0, 0, 0},																// 6
											   {0, 0, 0},																// 7
											   {NO, YES, NO},															// 8
											   {NO, YES, NO},															// 9
											   {0, INT16U_MAX, 0},														// 10
											   {0, INT16U_MAX, 0},														// 11
											   {0, INT16U_MAX, 0},														// 12
											   {0, 0, 0},																// 13
											   {0, 0, 0},																// 14
											   {0, INT16U_MAX, 0},														// 15
											   {0, 0, 0},																// 16
											   {0, 0, 0},																// 17
											   {NO, YES, NO},															// 18
											   {0, 50, 0},																// 19
											   {0, INT16U_MAX, 0},														// 20
											   {0, INT16U_MAX, 0},														// 21
											   {0, 0, 0},																// 22
											   {0, 0, 0},																// 23
											   {0, 0, 0},																// 24
											   {0, 0, 0},																// 25
											   {0, MAX_GATE_DRV_TURN_ON_DELAY, 0},										// 26
											   {0, INT16U_MAX, 0},														// 27
											   {0, 0, 0},																// 28
											   {DUT_TRIG_CROVU, DUT_TRIG_SCOPE, DUT_TRIG_SCOPE},						// 29
											   {0, 0, 0},																// 30
											   {0, 0, 0},																// 31
											   {0, 0, 0},																// 32
											   {0, 0, 0},																// 33
											   {0, 0, 0},																// 34
											   {0, 0, 0},																// 35
											   {0, 0, 0},																// 36
											   {0, 0, 0},																// 37
											   {0, 0, 0},																// 38
											   {0, 0, 0},																// 39
											   {0, 0, 0},																// 40
											   {0, IRR_MIN_MAX, 0},												// 41
											   {0, MAX_FCROVU_TRIG_OFFSET, 0},											// 42
											   {0, MAX_FCROVU_TRIG_OFFSET, 0},											// 43
											   {0, MAX_FCROVU_TRIG_OFFSET, 0},											// 44
											   {0, MAX_FCROVU_TRIG_OFFSET, 0},											// 45
											   {0, MAX_TQ_OFFSET, 0},													// 46
											   {0, MAX_TQ_OFFSET, 0},													// 47
											   {0, MAX_TQ_OFFSET, 0},													// 48
											   {0, MAX_TQ_OFFSET, 0},													// 49
											   {0, 0, 0},																// 50
											   {0, 0, 0},																// 51
											   {0, 0, 0},																// 52
											   {0, 0, 0},																// 53
											   {0, 0, 0},																// 54
											   {0, 0, 0},																// 55
											   {0, 0, 0},																// 56
											   {0, 0, 0},																// 57
											   {0, 0, 0},																// 58
											   {0, 0, 0},																// 59
											   {0, 0, 0},																// 60
											   {0, 0, 0},																// 61
											   {0, 0, 0},																// 62
											   {0, 0, 0},																// 63
											   {0, 0, 0},																// 64
											   {0, 0, 0},																// 65
											   {0, 0, 0},																// 66
											   {0, 0, 0},																// 67
											   {0, 0, 0},																// 68
											   {0, 0, 0},																// 69
											   {0, 0, 0},																// 70
											   {0, 0, 0},																// 71
											   {0, 0, 0},																// 72
											   {0, 0, 0},																// 73
											   {0, 0, 0},																// 74
											   {0, 0, 0},																// 75
											   {0, 0, 0},																// 76
											   {0, 0, 0},																// 77
											   {0, 0, 0},																// 78
											   {0, 0, 0},																// 79
											   {0, 0, 0},																// 80
											   {0, 0, 0},																// 81
											   {0, 0, 0},																// 82
											   {0, 0, 0},																// 83
											   {0, 0, 0},																// 84
											   {0, 0, 0},																// 85
											   {0, 0, 0},																// 86
											   {0, 0, 0},																// 87
											   {0, 0, 0},																// 88
											   {0, 0, 0},																// 89
											   {0, 0, 0},																// 90
											   {0, 0, 0},																// 91
											   {0, 0, 0},																// 92
											   {0, 0, 0},																// 93
											   {0, 0, 0},																// 94
											   {0, 0, 0},																// 95
											   {0, 0, 0},																// 96
											   {0, 0, 0},																// 97
											   {0, 0, 0},																// 98
											   {0, 0, 0},																// 99
											   {0, 0, 0},																// 100
											   {0, 0, 0},																// 101
											   {0, 0, 0},																// 102
											   {0, 0, 0},																// 103
											   {0, 0, 0},																// 104
											   {0, 0, 0},																// 105
											   {0, 0, 0},																// 106
											   {0, 0, 0},																// 107
											   {0, 0, 0},																// 108
											   {0, 0, 0},																// 109
											   {0, 0, 0},																// 110
											   {0, 0, 0},																// 111
											   {0, 0, 0},																// 112
											   {0, 0, 0},																// 113
											   {0, 0, 0},																// 114
											   {0, 0, 0},																// 115
											   {0, 0, 0},																// 116
											   {0, 0, 0},																// 117
											   {0, 0, 0},																// 118
											   {0, 0, 0},																// 119
											   {0, 0, 0},																// 120
                                    		   {0, INT16U_MAX, PULSE_TO_PULSE_DEF},										// 121
											   {SCOPE_IRR_LOW_AMPL_MIN, SCOPE_IRR_LOW_AMPL_MAX, SCOPE_IRR_LOW_AMPL_DEF},// 122
                                    		   {0, 0, 0},																// 123
                                    		   {0, 0, 0},																// 124
                                    		   {0, 0, 0},																// 125
                                    		   {LONG_TIMEOUT_MIN, LONG_TIMEOUT_MAX, LONG_TIMEOUT_DEF},					// 126
                                    		   {NO, YES, NO}															// 127
                                       };

const TableItemConstraint VConstraint[DATA_TABLE_WP_START - DATA_TABLE_WR_START] =
                                      {
                                    		   {MODE_QRR_ONLY, MODE_DVDT_ONLY, MODE_QRR_ONLY},							// 128
											   {DIRECT_CURRENT_MIN, DRCU_CURRENT_MAX, DIRECT_CURRENT_DEF},			// 129
											   {IDC_PULSE_WIDTH_MIN, IDC_PULSE_WIDTH_MAX, IDC_PULSE_WIDTH_DEF},			// 130
											   {0, DCU_I_RISE_RATE_MAX, DCU_I_RISE_RATE_DEF},							// 131
											   {REVERSE_RATE_MIN, REVERSE_RATE_MAX, REVERSE_RATE_DEF},					// 132
											   {OS_VOLATGE_MIN, OS_VOLATGE_MAX, OS_VOLATGE_DEF},						// 133
											   {OSV_RATE_MIN, OSV_RATE_MAX, OSV_RATE_DEF},								// 134
											   {TQ_SINGLE_PULSE_MIN, TQ_SINGLE_PULSE_MAX, TQ_SINGLE_PULSE_DEF},			// 135
											   {NO, YES, NO},															// 136
											   {OSV_CURRENT_MIN, OSV_CURRENT_MAX, OSV_CURRENT_DEF},						// 137
											   {CSU_VOLTAGE_MIN, CSU_VOLTAGE_MAX, CSU_VOLTAGE_DEF},						// 138
											   {CSU_VOLTAGE_HYST_MIN, CSU_VOLTAGE_HYST_MAX, CSU_VOLTAGE_HYST_DEF},		// 139
                                    		   {NO, YES, NO},															// 140
											   {0, RCU_CALIBRATION_TIME_MAX, 0},										// 141
											   {0, 0, 0},																// 142
                                    		   {0, 0, 0},																// 143
                                    		   {0, 0, 0},																// 144
                                    		   {0, 0, 0},																// 145
                                    		   {0, 0, 0},																// 146
                                    		   {0, 0, 0},																// 147
											   {0, 0, 0},																// 148
											   {0, 0, 0},																// 149
											   {0, INT16U_MAX, 0},														// 150
											   {0, INT16U_MAX, 0},														// 151
											   {0, INT16U_MAX, 0},														// 152
											   {NO, YES, NO},															// 153
											   {0, 0, 0},																// 154
											   {0, 0, 0},																// 155
											   {0, 0, 0},																// 156
											   {0, 0, 0},																// 157
											   {0, 0, 0},																// 158
											   {0, 0, 0},																// 159
											   {0, INT16U_MAX, 0},														// 160
											   {0, INT16U_MAX, 0},														// 161
											   {0, INT16U_MAX, 0},														// 162
											   {0, 0, 0},																// 163
											   {0, 0, 0},																// 164
											   {0, 0, 0},																// 165
											   {0, 0, 0},																// 166
											   {0, 0, 0},																// 167
											   {0, 0, 0},																// 168
											   {0, 0, 0},																// 169
											   {0, INT16U_MAX, 0},														// 170
											   {0, INT16U_MAX, 0},														// 171
											   {0, INT16U_MAX, 0},														// 172
											   {0, INT16U_MAX, 0},														// 173
											   {0, 0, 0},																// 174
											   {0, 0, 0},																// 175
											   {0, 0, 0},																// 176
											   {0, 0, 0},																// 177
											   {0, 0, 0},																// 178
											   {0, 0, 0},																// 179
											   {0, 0, 0},																// 180
											   {0, 0, 0},																// 181
											   {0, 0, 0},																// 182
											   {0, 0, 0},																// 183
											   {0, 0, 0},																// 184
											   {0, 0, 0},																// 185
											   {0, 0, 0},																// 186
											   {0, 0, 0},																// 187
											   {0, 0, 0},																// 188
											   {0, 0, 0},																// 189
											   {0, 0, 0},																// 190
											   {INT16U_MAX, 0, 0}														// 191
                                      };

// No more
