//========================================================
// 
// Rplayer処理[rightplayer.h]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
#ifndef _RIGHTPLAYER_H_
#define	_RIGHTPLAYER_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "motion.h"
#include "object.h"
#include "player_protocol.h"
#include "objectBillboardAnim.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CModel;	// モデルクラス
class CShadow;	// 影クラス
class CTriangle;	// トライアングルクラス
class CLeftPlayer;	// Lplayerクラス
class CBasePlayer;	// Bplayerクラス
class CMeshField;	// メッシュフィールドクラス

//=============================
// Rplayerクラス
//=============================
class CRightPlayer : public CObject
{
public:
	// モデルの種類
	typedef enum
	{
		MODEL_LOWERBACK = 0,	// 腰[0]
		MODEL_BODY,				// 胴体[1]
		MODEL_HEAD,				// 頭[2]
		MODEL_LEFTARM,			// 左腕[3]
		MODEL_LEFTHAND,			// 左手[4]
		MODEL_RIGHTARM,			// 右腕[5]
		MODEL_RIGHTHAND,		// 右手[6]
		MODEL_LEFTFOOT,			// 左足[7]
		MODEL_RIGHTFOOT,		// 右足[8]
		MODEL_MAX
	}MODEL;

	// モーションの種類
	typedef enum
	{
		MOTIONTYPE_NUTORAL = 0,	// 待機
		MOTIONTYPE_MOVE,		// 移動
		MOTIONTYPE_ATTACK,		// 攻撃
		MOTIONTYPE_RANKING,		// ランキング
		MOTIONTYPE_GAMECLEAR,	// ゲームクリア
		MOTIONTYPE_GAMEOVER,	// ゲームオーバー
		MOTIONTYPE_BYE,			// バイバイ
		MOTIONTYPE_SELECT_GAME,		// GAME START
		MOTIONTYPE_SELECT_TUTORIAL,	// TUTORIAL,
		MOTIONTYPE_SELECT_RANKING,	// RANKING
		MOTIONTYPE_SELECT_CREDIT,	// CREDIT
		MOTIONTYPE_APPLAUSE,		// 拍手
		MOTIONTYPE_MAX
	}MOTIONTYPE;

	// プレイヤーの攻撃状態
	typedef enum
	{
		ATTACKSTATE_NONE = 0,	// 何もしていない状態	
		ATTACKSTATE_GREEN,	// 緑
		ATTACKSTATE_VIOLET,	// 紫
		ATTACKSTATE_MAX
	}ATTACKSTATE;

	// プレイヤーのダメージ状態
	typedef enum
	{
		DAMAGESTATE_NONE = 0,	// 特殊状態でない
		DAMAGESTATE_DAMAGE,		// 通常やられ
		DAMAGESTATE_STAR,		// 無敵
		DAMAGESTATE_OVERHEAT,	// オーバーヒート[操作不能]
		DAMAGESTATE_MAX
	}DAMAGESTATE;

	// 攻撃の種類
	typedef enum
	{
		ATTACKTYPE_NONE = -1,	// 攻撃アイテム未所持
		ATTACKTYPE_GREEN,	// 緑
		ATTACKTYPE_VIOLET,	// 紫
		ATTACKTYPE_MAX
	}ATTACKTYPE;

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

	CRightPlayer(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CRightPlayer();
	static CRightPlayer* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	bool CollisionObsculate(D3DXVECTOR3 pos, D3DXVECTOR3 posOld);
	void SetAttackType(ATTACKTYPE type) { m_attackType = type; }
	ATTACKTYPE GetAttackType(void) { return m_attackType; }
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	D3DXVECTOR3 GetPositionOld(void) { return m_posOld; }
	D3DXVECTOR3 GetRotation(void) { return m_rot; }
	void SetRotationDest(D3DXVECTOR3 rot) { m_rotDest = rot; }
	void SetMove(D3DXVECTOR3 move) { m_move = move; }
	D3DXVECTOR3 GetMove(void) { return m_move; }
	void SetKnockBack(bool bKnockback) { m_bKnockback = bKnockback; }
	bool GetKnockBack(void) { return m_bKnockback; }
	void SetJump(bool bJump) { m_bJump = bJump; }
	bool GetJump(void) { return m_bJump; }
	void DisLife(int nAttack);
	void Recover(int nRecover);
	void Recover(float fRecover);
	float GetLife(void) { return m_fLife; }
	MOTIONTYPE GetMotionType(void) { return static_cast<MOTIONTYPE>(m_pMotion->GetType()); }
	void SetMotion(MOTIONTYPE motionType, bool bBrend, int nFrame) { m_pMotion->Set(motionType, bBrend, nFrame); }
	float GetSpeed(void) { return m_fSpeed; }
	void SetState(DAMAGESTATE state, int nCounter) { m_damageState = state; m_nCntState = nCounter; }
	int GetAttackTime(void) { return m_nAttackCounter; }
	ATTACKSTATE GetAttackState(void) { return m_attackState; }
	DAMAGESTATE GetDamageState(void) { return m_damageState; }
	bool GetSmokeGenerate(void) { return m_bSmokeGenerate; }
	D3DXMATRIX GetMatrix(void) { return m_mtxWorld; }
	void SetPressAnim(bool bDisp) { m_pPressAnim->SetDisp(bDisp); }
#ifndef ENABLE_PLAYERMANAGER
	void KnockBack(void);
#endif

#ifdef ENEBLE_SWITCHING
	void SwitchingType(void);
	int GetSwitchCounter(void) { return m_nSwitchCounter; }
#endif // ENEBLE_SWITCHING

private:
	void UpdateTitle(void);
	void UpdateTutorial(void);
	void UpdateGame(void);
	void UpdateResult(void);
	void ColorChanger(void);
	void Move(void);
	void Attack(CTriangle* pTriangle);
	void Switching(void);
	void DamageStateManager(void);
	void AttackStateManager(CTriangle* pTriangle);
	void OverHeat(void);
	void MotionStandard(void);
	void MotionAbnormal(void);
#ifndef ENABLE_PLAYERMANAGER
	void ClashPlayer(CLeftPlayer* pLeftPlayer);
	void CrossPlayer(CLeftPlayer* pLeftPlayer, CBasePlayer* pBasePlayer);
	void CrossBase(CLeftPlayer* pLeftPlayer, CBasePlayer* pBasePlayer, CTriangle* pTriangle);
	void DistanceToBase(D3DXVECTOR3 posBase);
#endif
	void CollisionMesh(CMeshField* pMeshField);
	void RadiusLimit(CBasePlayer* pBasePlayer);
	void VibrationManager(CLeftPlayer* pLeftPlayer, CBasePlayer* pBasePlayer);
	void GenericUpdate(void);
	void SmokeGenerator(void);
#ifndef ENABLE_PLAYERMANAGER
	void AngleManager(CLeftPlayer* pLeftPlayer, CBasePlayer* pBasePlayer);
#endif
	D3DXVECTOR3	m_pos;		// モデルの位置
	D3DXVECTOR3	m_posOld;	// モデルの1フレーム前の位置
	D3DXVECTOR3	m_move;		// モデルの移動量
	D3DXVECTOR3	m_rot;		// モデルの向き
	D3DXVECTOR3	m_rotDest;	// モデルの目的の向き
	D3DXMATRIX m_mtxWorld;	// ワールドマトリックス
	CModel* m_apModel[MODEL_MAX];	// モデルのポインタ
	int m_nNumModel;		// モデル総数
	CMotion* m_pMotion;		// モーション情報
	CShadow* m_pShadow;		// 影情報
	float m_fSpeed;			// 移動速度
	ATTACKTYPE m_attackType;	// 攻撃の種類
	ATTACKSTATE m_attackState;	// 攻撃ステート
	DAMAGESTATE m_damageState;	// ダメージステート
	COLORCHANGER	m_colorChenger;	// 色の自動変更
	D3DXCOLOR		m_col;			// 色
	int m_nCntState;			// ステート管理カウンター
	float m_fDistance;		// 現在の距離
	float m_fDistanceOld;	// 過去の距離
	bool m_bJump;				// ジャンプ状態
	bool m_bKnockback;			// ノックバック状態を管理
	int m_nKnockbackCounter;	// ノックバックカウンター
	float m_fLife;				// 体力
	int m_nAttackCounter;	// 攻撃継続時間
	int m_nIdx;	// インデックス
#ifdef ENEBLE_SWITCHING
	bool m_bSwiching;	// 攻撃方法切り替え管理[true : 切り替え可能 / false : 切り替え不可能]
	int m_nSwitchCounter;	// 切り替え間隔を設定
#endif // ENEBLE_SWITCHING
	int m_nSmokeCounter;	// 煙生成間隔をカウント
	int m_nSmokeInterval;	// 煙生成間隔を管理
	bool m_bSmokeGenerate;			// 煙の生成情報
	CBillboardAnim* m_pPressAnim;		// 有効攻撃表示
};

#endif