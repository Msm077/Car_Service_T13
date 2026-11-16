
#ifndef DEFS_H
#define DEFS_H

// This file contains some global constants and definitions to be used in the project.

enum Stype 
{
	WASHING,
	MECH,
	ELECTRICAL,
	DIAGNOSIS,
};

enum Status {
	IDLE,
	ERLY,
	LATE,
	REDY,
	DIAG,
	WAIT,
	SERV,
	CNCL,
	FNSH,
};

enum Availability {
	FREE,
	BUSY,
};

enum SequenceType {
	SS,
	FS,
};

#endif