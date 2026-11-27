//========================================================
// 
// ゲームUI処理[gameUI.h]
// Author : Kajino Hiyori _Create2026/07/27
//
//========================================================
#ifndef _GAME_UI_H_
#define _GAME_UI_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"
#include "player_protocol.h"

//=============================
// 前方宣言
//=============================
class CPolygon2D;	// ポリゴン2Dクラス
class CLeftPlayer;		// Lplayerクラス
class CRightPlayer;		// Rplayerクラス
class CBasePlayer;		// Bplayerクラス

//=============================
// ゲームUIクラス
//=============================
class CGameUI : public CObject
{
public:
	// UIの種類
	typedef enum
	{
		TYPE_BASEBG = 0,	// 基礎部分の背景
		TYPE_BASEFRAME,		// 基礎部分のフレーム
		TYPE_RMETERBG,		// Rメーターの背景
		TYPE_RMETERWARNING,	// Rメーターのオーバーヒートライン
#ifdef ENEBLE_SWITCHING
		TYPE_RSWITCHBG,		// Rメーターの攻撃切り替えゲージ背景
		TYPE_RSWITCHFRAME,	// Rメーターの攻撃切り替えゲージフレーム
#endif
		TYPE_RATTACKBG,		// Rメーターの攻撃時間背景
		TYPE_RATTACKFRAME,	// Rメーターの攻撃時間フレーム
		TYPE_RNEEDLE,		// Rメーターの針
		TYPE_RMETERFRAME,	// Rメーターのフレーム
		TYPE_LMETERBG,		// Lメーターの背景
		TYPE_LMETERWARNING,	// Lメーターのオーバーヒートライン
#ifdef ENEBLE_SWITCHING
		TYPE_LSWITCHBG,		// Lメーターの攻撃切り替えゲージ背景
		TYPE_LSWITCHFRAME,	// Lメーターの攻撃切り替えゲージフレーム
#endif
		TYPE_LATTACKBG,		// Lメーターの攻撃時間背景
		TYPE_LATTACKFRAME,	// Lメーターの攻撃時間フレーム
		TYPE_LNEEDLE,		// Lメーターの針
		TYPE_LMETERFRAME,	// Lメーターのフレーム
		TYPE_RLIFE01,		// 右側の体力1
		TYPE_RLIFE02,		// 右側の体力2
		TYPE_RLIFE03,		// 右側の体力3
		TYPE_RLIFE04,		// 右側の体力4
		TYPE_RLIFE05,		// 右側の体力5
		TYPE_RLIFE06,		// 右側の体力6
		TYPE_RLIFE07,		// 右側の体力7
		TYPE_RLIFE08,		// 右側の体力8
		TYPE_RLIFE09,		// 右側の体力9
		TYPE_RLIFE10,		// 右側の体力10
		TYPE_LLIFE01,		// 左側の体力1
		TYPE_LLIFE02,		// 左側の体力2
		TYPE_LLIFE03,		// 左側の体力3
		TYPE_LLIFE04,		// 左側の体力4
		TYPE_LLIFE05,		// 左側の体力5
		TYPE_LLIFE06,		// 左側の体力6
		TYPE_LLIFE07,		// 左側の体力7
		TYPE_LLIFE08,		// 左側の体力8
		TYPE_LLIFE09,		// 左側の体力9
		TYPE_LLIFE10,		// 左側の体力10
		TYPE_MAX
	}TYPE;

	CGameUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CGameUI();
	static CGameUI* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void UpdateTutorial(void);
	void UpdateGame(void);
	void UpdateBaseLife(CBasePlayer* pBasePlayer);
	void UpdateLeftLife(CLeftPlayer* pLeftPlayer);
	void UpdateRightLife(CRightPlayer* pRightPlayer);
	void UpdateLeftSwitch(CLeftPlayer* pLeftPlayer);
	void UpdateRightSwitch(CRightPlayer* pRightPlayer);
	void UpdateLeftAttack(CLeftPlayer* pLeftPlayer);
	void UpdateRightAttack(CRightPlayer* pRightPlayer);
	void ChangeColor(int nLife);
	float m_fLeftNeedle;	// 表示中のLplayer体力
	float m_fRightNeedle;	// 表示中のRplayer体力
	CPolygon2D* m_apPolygon[TYPE_MAX];	// ポリゴン情報
	static const char* m_apFileName[TYPE_MAX];	// 共有テクスチャ名
};

#endif // !_GAME_UI_H_

