#pragma once

#include "DefCommon.h"
#include "DefStruct.h"

#include <math.h>

class CTransform
{
public:
	CTransform(void);
	~CTransform(void);


public:
	void _convert_to_TOPEngData(TOPEngPattern_t* pPatternData);
	void _rotate_pattern(TOPEngPattern_t* pPatternData, TOPEngPattern_t* pRotatedPatternData, Align_t* pAlignData);


private:
	TOPEngPattern_t patternData;
};

