//========================================================
// 
// ランキングUI処理[rankingUI.h]
// Author : Kajino Hiyori _Create2026/08/25
//
//========================================================
#ifndef _RANKING_UI_H_
#define _RANKING_UI_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// 前方宣言
//=============================
class CPolygon2D;	// ポリゴン2Dクラス

//=============================
// ランキングUIクラス
//=============================
class CRankingUI : public CObject
{
public:
	// UIの種類
	typedef enum
	{
		TYPE_RANKING = 0,	// RANKING
		TYPE_1ST,			// 1ST
		TYPE_2ND,			// 2ND
		TYPE_3RD,			// 3RD
		TYPE_4TH,			// 4TH
		TYPE_5TH,			// 5TH
		TYPE_YOURS,			// YOURS
		TYPE_MAX
	}TYPE;

	CRankingUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CRankingUI();
	static CRankingUI* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void UpdateRanking(void);
	CPolygon2D* m_apPolygon[TYPE_MAX];	// ポリゴン情報
	static const char* m_apFileName[TYPE_MAX];	// 共有テクスチャ名
};

#endif // !_GAME_UI_H_

