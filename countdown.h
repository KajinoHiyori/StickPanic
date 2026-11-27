//========================================================
// 
// カウントダウン処理[countdown.h]
// Author : Kajino Hiyori _Create2026/08/03
//
//========================================================
#ifndef _COUNTDOWN_H_
#define _COUNTDOWN_H_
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
// カウントダウンクラス
//=============================
class CCountDown : public CObject
{
public:
	// テクスチャの種類
	typedef enum
	{
		TYPE_SPOTLIGHT = 0,	// スポットライト[1]
		TYPE_UFO,			// UFO[0]
		TYPE_THREE,			// 3[2]
		TYPE_TWO,			// 2[3]
		TYPE_ONE,			// 1[4]
		TYPE_GO,			// GO!!![5]
		TYPE_MAX
	}TYPE;

	// 状態管理
	typedef enum
	{
		PHASE_NONE = 0,		// 初期化
		PHASE_THREE,		// 3
		PHASE_TWO,			// 2
		PHASE_ONE,			// 1
		PHASE_GO,			// GO!!!
		PHASE_LIGHT,		// ライトを収縮
		PHASE_UFORETURN,	// UFO帰還
		PHASE_MAX
	}PHASE;

	CCountDown(CObject::PRIORITY priority = CObject::PRIORITY_COUNTDOWN);
	~CCountDown();
	static CCountDown* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void UpdateGame(void);
	void UpdatePhaseNone(void);
	void UpdatePhase3(void);
	void UpdatePhase2(void);
	void UpdatePhase1(void);
	void UpdatePhaseGo(void);
	void UpdatePhaseLight(void);
	void UpdatePhaseUfo(void);
	int m_nCountdownCounter;	// カウントダウンカウンター
	PHASE m_phase;		// フェーズ情報
	CPolygon2D* m_apPolygon[TYPE_MAX];	// ポリゴン情報
	static const char* m_apFileName[TYPE_MAX];	// テクスチャ名
	bool m_bDisp;	// 表示管理
};

#endif // !_COUNTDOWN_H_