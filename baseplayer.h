//========================================================
// 
// Bplayer処理[baseplayer.h]
// Author : Kajino Hiyori _Create2026/06/09
//
//========================================================
#ifndef _BASEPLAYER_H_
#define	_BASEPLAYER_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"
#include "player_protocol.h"
#include "game.h"

//=============================
// 前方宣言
//=============================
class CModel;	// モデルクラス
class CMotion;	// モーションクラス
class CShadow;	// 影クラス
class CMeshField;	// メッシュフィールドクラス
class CLeftPlayer;	// Lplayer
class CRightPlayer;	// Rplayer

//=============================
// Rplayerクラス
//=============================
class CBasePlayer : public CObject
{
public:
	// モデルの種類
	typedef enum
	{
		MODEL_BASE = 0,	// ベース
		MODEL_MAX
	}MODEL;

	// モーションの種類
	typedef enum
	{
		MOTIONTYPE_NUTORAL = 0,	// 待機
		MOTIONTYPE_MAX
	}MOTIONTYPE;

	// プレイヤーのダメージ状態
	typedef enum
	{
		DAMAGESTATE_NONE = 0,	// 特殊状態でない
		DAMAGESTATE_DAMAGE,		// 通常やられ
		DAMAGESTATE_STAR,		// 無敵
		DAMAGESTATE_MAX
	}DAMAGESTATE;

	// 色の変更[無敵のみ適応]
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

	CBasePlayer(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CBasePlayer();
	static CBasePlayer* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	bool CollisionObsculate(D3DXVECTOR3 pos, D3DXVECTOR3 posOld);
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	D3DXVECTOR3 GetPositionOld(void) { return m_posOld; }
	void SetRotation(D3DXVECTOR3 rot) { m_rot = rot; }
	D3DXVECTOR3 GetRotation(void) { return m_rot; }
	D3DXVECTOR3 GetMove(void) { return m_move; }
	float GetRadius(void) { return m_fRadius; }
	void DisLife(int nAttack);
	void Recover(int nRecover);
	int GetLife(void) { return m_nLife; }
	void SetState(DAMAGESTATE state, int nCounter) { m_damageState = state; m_nCntState = nCounter; }
	DAMAGESTATE GetDamageState(void) { return m_damageState; }
	bool GetSmokeGenerate(void) { return m_bSmokeGenerate; }
	float GetLRDistance(void) { return m_fDistance; }
	D3DXCOLOR GetEnableMove(void) { return m_colMove; }

private:
	void UpdateTitle(void);
	void UpdateTutorial(void);
	void UpdateGame(void);
	void UpdateResult(void);
	void UpdateRanking(void);
	void UpdateCredit(void);
	void ColorChanger(void);
	void DamageStateManager(void);
	void Calculation(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight);
	void Direction(void);
	void Following(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer);
	void CollisionMesh(CMeshField* pMeshField);
	void Floating(void);
	void SmokeGenerator(void);
	D3DXVECTOR3	m_pos;		// モデルの位置
	D3DXVECTOR3	m_posOld;	// モデルの1フレーム前の位置
	D3DXVECTOR3	m_move;		// モデルの移動量
	D3DXVECTOR3	m_rot;		// モデルの向き
	D3DXVECTOR3	m_rotDest;	// モデルの目的の向き
	D3DXVECTOR3 m_posCenter;	// LRplayerの中点
	D3DXMATRIX m_mtxWorld;	// ワールドマトリックス
	CModel* m_apModel[MODEL_MAX];	// モデルのポインタ
	int m_nNumModel;		// モデル総数
	CMotion* m_pMotion;		// モーション情報
	CShadow* m_pShadow;		// 影情報
	float m_fSpeed;			// 移動速度
	float m_fDistance;	// L/Rプレイヤー間の距離
	float m_fRadius;	// L/Rプレイヤーの行動範囲
	float m_fDistanceLeft;	// Lplayerとの距離
	float m_fDistanceRight;	// Rplayerとの距離
	int m_nLife;		// 体力
	int m_nCntFloating;	// 浮遊間隔をカウント
	float m_fFloating;	// 高度
	float m_fFloatingDest;	// 高度目的値
	DAMAGESTATE m_damageState;	// ダメージステート
	int m_nCntState;			// ステート管理カウンター
	COLORCHANGER	m_colorChenger;	// 色の自動変更
	D3DXCOLOR		m_col;			// 色
	int m_nSmokeCounter;	// 煙生成間隔をカウント
	int m_nSmokeInterval;	// 煙生成間隔を管理
	bool m_bSmokeGenerate;	// 煙の生成情報
	D3DXCOLOR m_colMove;	// 移動状態の色を指定[RED : 停止 / YELLOW : 加速なし / GREEN : 移動]
	bool m_bShake;			// 被弾時の振動を管理
};

#endif