#include "StdAfx.h"
#include "Transform.h"


CTransform::CTransform(void)
{
}


CTransform::~CTransform(void)
{
}


void CTransform::_rotate_pattern(TOPEngPattern_t* pPatternData, TOPEngPattern_t* pRotatedPatternData, Align_t* pAlignData)
{
	int nAlignMode = pAlignData->nAlignMode;
	float fAngleOffset;
	
	TOPEngPoint_t ref_center, insp_center;
	TOPEngPoint_t center_offset;

	TOPEngPoint_t ref_p1, ref_p2, ref_p3, ref_p4;	//LT, LB, RB, RT 순서
	TOPEngPoint_t insp_p1, insp_p2, insp_p3, insp_p4;	//LT, LB, RB, RT 순서	
	
	switch(nAlignMode)
	{
	case TOPEngDefine::LT_RB:
		memcpy(&ref_p1, &pAlignData->refPoint[0], sizeof(TOPEngPoint_t));
		memcpy(&ref_p3, &pAlignData->refPoint[2], sizeof(TOPEngPoint_t));
		memcpy(&insp_p1, &pAlignData->inspPoint[0], sizeof(TOPEngPoint_t));
		memcpy(&insp_p3, &pAlignData->inspPoint[2], sizeof(TOPEngPoint_t));

		insp_center.dPoint[CoorindateDefine::X] = (insp_p1.dPoint[CoorindateDefine::X] + insp_p3.dPoint[CoorindateDefine::X]) / 2;
		insp_center.dPoint[CoorindateDefine::Y] = (insp_p1.dPoint[CoorindateDefine::Y] + insp_p3.dPoint[CoorindateDefine::Y]) / 2;

		ref_center.dPoint[CoorindateDefine::X] = (ref_p1.dPoint[CoorindateDefine::X] + ref_p3.dPoint[CoorindateDefine::X]) / 2;
		ref_center.dPoint[CoorindateDefine::Y] = (ref_p1.dPoint[CoorindateDefine::Y] + ref_p3.dPoint[CoorindateDefine::Y]) / 2;

		center_offset.dPoint[CoorindateDefine::X] = insp_center.dPoint[CoorindateDefine::X] - ref_center.dPoint[CoorindateDefine::X];
		center_offset.dPoint[CoorindateDefine::Y] = insp_center.dPoint[CoorindateDefine::Y] - ref_center.dPoint[CoorindateDefine::Y];

		fAngleOffset = atan2(fabs(ref_p3.dPoint[CoorindateDefine::Y] - ref_p1.dPoint[CoorindateDefine::Y]), fabs(ref_p3.dPoint[CoorindateDefine::X] - ref_p1.dPoint[CoorindateDefine::X]))
			- atan2(fabs(insp_p3.dPoint[CoorindateDefine::Y] - insp_p1.dPoint[CoorindateDefine::Y]), fabs(insp_p3.dPoint[CoorindateDefine::X] - insp_p1.dPoint[CoorindateDefine::X]));
		break;
	case TOPEngDefine::LB_RT:		
		memcpy(&ref_p2, &pAlignData->refPoint[1], sizeof(TOPEngPoint_t));		
		memcpy(&ref_p4, &pAlignData->refPoint[3], sizeof(TOPEngPoint_t));		
		memcpy(&insp_p2, &pAlignData->inspPoint[1], sizeof(TOPEngPoint_t));		
		memcpy(&insp_p4, &pAlignData->inspPoint[3], sizeof(TOPEngPoint_t));

		insp_center.dPoint[CoorindateDefine::X] = (insp_p2.dPoint[CoorindateDefine::X] + insp_p4.dPoint[CoorindateDefine::X]) / 2;
		insp_center.dPoint[CoorindateDefine::Y] = (insp_p2.dPoint[CoorindateDefine::Y] + insp_p4.dPoint[CoorindateDefine::Y]) / 2;

		ref_center.dPoint[CoorindateDefine::X] = (ref_p2.dPoint[CoorindateDefine::X] + ref_p4.dPoint[CoorindateDefine::X]) / 2;
		ref_center.dPoint[CoorindateDefine::Y] = (ref_p2.dPoint[CoorindateDefine::Y] + ref_p4.dPoint[CoorindateDefine::Y]) / 2;

		center_offset.dPoint[CoorindateDefine::X] = insp_center.dPoint[CoorindateDefine::X] - ref_center.dPoint[CoorindateDefine::X];
		center_offset.dPoint[CoorindateDefine::Y] = insp_center.dPoint[CoorindateDefine::Y] - ref_center.dPoint[CoorindateDefine::Y];

		fAngleOffset = atan2(fabs(insp_p4.dPoint[CoorindateDefine::Y] - insp_p2.dPoint[CoorindateDefine::Y]), fabs(insp_p4.dPoint[CoorindateDefine::X] - insp_p2.dPoint[CoorindateDefine::X]))
			- atan2(fabs(ref_p4.dPoint[CoorindateDefine::Y] - ref_p2.dPoint[CoorindateDefine::Y]), fabs(ref_p4.dPoint[CoorindateDefine::X] - ref_p2.dPoint[CoorindateDefine::X]));
		break;
	case TOPEngDefine::LT_RB_LB_RT:
		memcpy(&ref_p1, &pAlignData->refPoint[0], sizeof(TOPEngPoint_t));
		memcpy(&ref_p2, &pAlignData->refPoint[1], sizeof(TOPEngPoint_t));
		memcpy(&ref_p3, &pAlignData->refPoint[2], sizeof(TOPEngPoint_t));
		memcpy(&ref_p4, &pAlignData->refPoint[3], sizeof(TOPEngPoint_t));
		memcpy(&insp_p1, &pAlignData->inspPoint[0], sizeof(TOPEngPoint_t));
		memcpy(&insp_p2, &pAlignData->inspPoint[1], sizeof(TOPEngPoint_t));
		memcpy(&insp_p3, &pAlignData->inspPoint[2], sizeof(TOPEngPoint_t));
		memcpy(&insp_p4, &pAlignData->inspPoint[3], sizeof(TOPEngPoint_t));
		break;
	}

	int nPointCount = pPatternData->nPointCount;

	TOPEngPoint_t normalized_point;
	TOPEngPattern_t ref_pattern_data, rotated_pattern_data;
	memcpy(&ref_pattern_data, pPatternData, sizeof(TOPEngPattern_t));
	memcpy(&rotated_pattern_data, pPatternData, sizeof(TOPEngPattern_t));

	double dRadius = 0.0;
	float fAngle = 0.0;

	double dRadiusMid = 0.0;
	float fAngleMid = 0.0;

	double dRadiusEnd = 0.0;
	float fAngleEnd = 0.0;


	for(int i=0; i<nPointCount; i++)
	{
		normalized_point.dPoint[CoorindateDefine::X] = ref_pattern_data.pointData[i].dPoint[CoorindateDefine::X] - ref_center.dPoint[CoorindateDefine::X];
		normalized_point.dPoint[CoorindateDefine::Y] = ref_pattern_data.pointData[i].dPoint[CoorindateDefine::Y] - ref_center.dPoint[CoorindateDefine::Y];
		normalized_point.dPointCirMid[CoorindateDefine::X] = ref_pattern_data.pointData[i].dPointCirMid[CoorindateDefine::X] - ref_center.dPoint[CoorindateDefine::X];
		normalized_point.dPointCirMid[CoorindateDefine::Y] = ref_pattern_data.pointData[i].dPointCirMid[CoorindateDefine::Y] - ref_center.dPoint[CoorindateDefine::Y];
		normalized_point.dPointCirEnd[CoorindateDefine::X] = ref_pattern_data.pointData[i].dPointCirEnd[CoorindateDefine::X] - ref_center.dPoint[CoorindateDefine::X];
		normalized_point.dPointCirEnd[CoorindateDefine::Y] = ref_pattern_data.pointData[i].dPointCirEnd[CoorindateDefine::Y] - ref_center.dPoint[CoorindateDefine::Y];

		dRadius = sqrt(normalized_point.dPoint[CoorindateDefine::X]*normalized_point.dPoint[CoorindateDefine::X] + normalized_point.dPoint[CoorindateDefine::Y]*normalized_point.dPoint[CoorindateDefine::Y]);
		fAngle = atan2(normalized_point.dPoint[CoorindateDefine::Y], normalized_point.dPoint[CoorindateDefine::X]);

		dRadiusMid = sqrt(normalized_point.dPointCirMid[CoorindateDefine::X]*normalized_point.dPointCirMid[CoorindateDefine::X] + normalized_point.dPointCirMid[CoorindateDefine::Y]*normalized_point.dPointCirMid[CoorindateDefine::Y]);
		fAngleMid = atan2(normalized_point.dPointCirMid[CoorindateDefine::Y], normalized_point.dPointCirMid[CoorindateDefine::X]);

		dRadiusEnd = sqrt(normalized_point.dPointCirEnd[CoorindateDefine::X]*normalized_point.dPointCirEnd[CoorindateDefine::X] + normalized_point.dPointCirEnd[CoorindateDefine::Y]*normalized_point.dPointCirEnd[CoorindateDefine::Y]);
		fAngleEnd = atan2(normalized_point.dPointCirEnd[CoorindateDefine::Y], normalized_point.dPointCirEnd[CoorindateDefine::X]);

		rotated_pattern_data.pointData[i].dPoint[CoorindateDefine::X] = dRadius*cos(fAngle + fAngleOffset) + ref_center.dPoint[CoorindateDefine::X] + center_offset.dPoint[CoorindateDefine::X];
		rotated_pattern_data.pointData[i].dPoint[CoorindateDefine::Y] = dRadius*sin(fAngle + fAngleOffset) + ref_center.dPoint[CoorindateDefine::Y] + center_offset.dPoint[CoorindateDefine::Y];

		rotated_pattern_data.pointData[i].dPointCirMid[CoorindateDefine::X] = dRadiusMid*cos(fAngleMid + fAngleOffset) + ref_center.dPoint[CoorindateDefine::X] + center_offset.dPoint[CoorindateDefine::X];
		rotated_pattern_data.pointData[i].dPointCirMid[CoorindateDefine::Y] = dRadiusMid*sin(fAngleMid + fAngleOffset) + ref_center.dPoint[CoorindateDefine::Y] + center_offset.dPoint[CoorindateDefine::Y];

		rotated_pattern_data.pointData[i].dPointCirEnd[CoorindateDefine::X] = dRadiusEnd*cos(fAngleEnd + fAngleOffset) + ref_center.dPoint[CoorindateDefine::X] + center_offset.dPoint[CoorindateDefine::X];
		rotated_pattern_data.pointData[i].dPointCirEnd[CoorindateDefine::Y] = dRadiusEnd*sin(fAngleEnd + fAngleOffset) + ref_center.dPoint[CoorindateDefine::Y] + center_offset.dPoint[CoorindateDefine::Y];
	}

	memcpy(pRotatedPatternData, &rotated_pattern_data, sizeof(TOPEngPattern_t));
}

