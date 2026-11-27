//========================================================
// 
// アイテム処理[item.h]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
#ifndef _ITEM_H_
#define	_ITEM_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CModel;	// モデルクラス
class CItemDeliver;	// アイテム運搬クラス
class CLeftPlayer;		// Lplayerクラス
class CRightPlayer;		// Rplayerクラス
class CBasePlayer;		// Bplayerクラス
class CMeshField;		// メッシュフィールドクラス

//=============================
// アイテムクラス
//=============================
class CItem : public CObjectX
{
public:
	// アイテムの種類
	typedef enum
	{
		TYPE_NONE = -1,	// アイテム無し
		TYPE_RECOVER,	// 回復[0]
		TYPE_STAR,		// 無敵[1]
		TYPE_MAX
	}TYPE;

	// アイテムの状態
	typedef enum
	{
		STATE_DELIVER = 0,	// 運搬中
		STATE_FALLING,		// 落下中
		STATE_FIELD,		// フィールド上待機
		STATE_HOMING,		// 追尾
		STATE_MAX
	}STATE;

	// 追従タイプ
	typedef enum
	{
		HOMING_NONE = 0,	// ホーミング無し
		HOMING_LEFT,		// Lplayerに追従
		HOMING_RIGHT,		// Rplayerに追従
		HOMING_BASE,		// 基点に追従
		HOMING_MAX
	}HOMING;

	// 色の変更[STARのみ適応]
	typedef enum
	{
		COLORCHANGER_NONE = -1,
		ADDBLUE,	// B++
		DISRED,		// R--
		ADDGREEN,	// G++
		DISBLUE,	// B--
		ADDRED,		// R++
		DISGREEN,	// G--
		COLORCHANGER_MAX
	}COLORCHANGER;

	static CItem* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type, STATE state);
	CItem(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CItem();
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type, STATE state);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void DisLife(int nAttack);
	void Release(void);
	static void Generator(void);
	static void SetInterval(int nInterval) { m_nGenerateInterval = nInterval; }
	static void ResetCounter(void);
	static int GetNumAll(void) { return m_nNumAll; }

private:
	void UpdateDeliver(void);
	void UpdateFalling(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CMeshField* pMeshField);
	void UpdateField(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CMeshField* pMeshField);
	void UpdateHoming(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CMeshField* pMeshField);
	void GenericUpdate(void);
	void UpdateTutorial(void);
	void UpdateGame(void);
	void ColorChanger(void);
	D3DXVECTOR3 m_move;		// 移動量
	D3DXVECTOR3 m_posDest;	// 目的地
	D3DXVECTOR3	m_rotDest;	// モデルの目的の向き
	float m_fCntFrame;		// 処理フレーム数
	D3DXCOLOR m_col;	// 色
	TYPE m_type;	// 種類
	STATE m_state;	// 状態
	HOMING m_homing;	// 追従対象を管理
	int m_nLife;	// 体力
	CItemDeliver* m_pItemDeliver;	// アイテム運搬情報
	COLORCHANGER m_colorChenger;	// 色の自動変更
	static int m_nGenerateInterval;	// アイテム生成間隔
	static int m_nGenerateCounter;	// アイテム生成カウンター
	static int m_nNumAll;	// 総数
	static const char* m_apFileName[TYPE_MAX];	// 共有モデル名
};

#endif