//========================================================
// 
// 敵処理[enemy.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _ENEMY_H_
#define	_ENEMY_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"
#include "shadow.h"

//=============================
// マクロ定義
//=============================
#define JUMP				(20.0f)				// ジャンプ
#define SHADOW				(10.0f)				// 影の大きさ
#define CORRECTION_ROT		(0.2f)				// 回転の減衰係数
#define CORRECTION_MOVE		(0.1f)				// 移動の減衰係数
#define RIGHT				(D3DX_PI / 2)					// 右を向く
#define LEFT				(-(D3DX_PI / 2))				// 左を向く
#define BACK				(D3DX_PI)						// 後ろを向く
#define FRONT				(0.0f)							// 正面を向く
#define RIGHT_BACK			(D3DX_PI / 4 + D3DX_PI / 2)		// 右後ろ
#define RIGHT_FRONT			(D3DX_PI / 4)					// 右手前
#define LEFT_BACK			(-(D3DX_PI / 4 + D3DX_PI / 2))	// 左後ろ
#define LEFT_FRONT			(-(D3DX_PI / 4))				// 左手前
#define GRAVITY				(0.5f)		// 重力
#define ATTACK_KNOCKBACK	(-2.0f)		// 攻撃時のノックバック
#define ENEMY_BRENDFRAME	(10)		// ブレンドモーション
#define CYLINDER_RADIUS		(70.0f)		// シリンダー半径
#define CYLINDER_HEIGHT		(475.0f)	// シリンダー高さ

//=============================
// 前方宣言
//=============================
class CModel;	// モデルクラス
class CMotion;	// モーションクラス
class CHoming;	// ホーミングクラス
class CScene;	// シーンクラス
class CBasePlayer;	// Bplayerクラス

//=============================
// 敵クラス
//=============================
class CEnemy : public CObject
{
public:
	// モデルの種類
	typedef enum
	{
		MODEL_LOWERBACK = 0,	// 腰[0]
		MODEL_BODY,				// 胴体[1]
		MODEL_HEAD,				// 頭[2]
		MODEL_LEFTARM,			// 左腕[3]
		MODEL_RIGHTARM,			// 右腕[4]
		MODEL_LEFTFOOT,			// 左足[5]
		MODEL_RIGHTFOOT,		// 右足[6]
		MODEL_MAX
	}MODEL;

	// モーションの種類
	typedef enum
	{
		MOTIONTYPE_NUTORAL = 0,	// 待機
		MOTIONTYPE_MOVE,		// 移動
		MOTIONTYPE_MAX
	}MOTIONTYPE;

	// 種類
	typedef enum
	{
		TYPE_RUNNING = 0,	// UFO追従
		TYPE_BOMB,			// 爆発
		TYPE_BURNING,		// 高速燃焼
		TYPE_PATROL,		// 巡回
		TYPE_ESCAPE,		// 逃亡
		TYPE_MAX
	}TYPE;

	// 色ごとの種類
	typedef enum
	{
		COLORTYPE_GREEN = 0,	// 緑
		COLORTYPE_VIOLET,		// 紫
		COLORTYPE_MAX
	}COLORTYPE;

	// ダメージの種類
	typedef enum
	{
		DAMAGETYPE_GREEN = 0,	// 緑
		DAMAGETYPE_VIOLET,		// 紫
		DAMAGETYPE_MAX
	}DAMAGETYPE;

	// 敵の状態
	typedef enum
	{
		STATE_APPEAR = 0,	// 出現中
		STATE_WAITING,		// 待機中
		STATE_HOMING,		// 追従中
		STATE_PATROL,		// 巡回中
		STATE_RETURNING,	// 追従から帰還中
		STATE_ESCAPE,		// 逃亡中
		STATE_MAX
	}STATE;

	// ダメージ状態を管理
	typedef enum
	{
		DAMAGESTATE_NONE = 0,		// ダメージを受けていない
		DAMAGESTATE_DAMAGE,			// ダメージを受けている
		DAMAGESTATE_HEAVYDAMAGE,	// 強攻撃を受けている
		DAMAGESTATE_DEATH,			// 死亡
		DAMAGESTATE_MAX
	}DAMAGESTATE;

	// ダメージ時の色管理
	typedef enum
	{
		COLORSTATE_NONE = 0,	// 通常色
		COLORSTATE_CHANGE,		// 色変更中
		COLORSTATE_MAX
	}COLORSTATE;

	CEnemy(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CEnemy();
	static CEnemy* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetHoming(bool bHoming);
	void SetState(STATE state) { m_state = state; }
	STATE GetState(void) { return m_state; }
	void SetDamageState(DAMAGESTATE damageState) { m_damageState = damageState; }
	DAMAGESTATE GetDamageState(void) { return m_damageState; }
	void SetLife(int nLife) { m_nLife = nLife; }
	void DisLife(int nAttack, DAMAGETYPE damageType, bool bPenetration);
	int GetLife(void) { return m_nLife; }
	void SetJump(bool bJump) { m_bJump = bJump; }
	bool GetJump(void) { return m_bJump; }
	void SetShadow(D3DXVECTOR3 pos, D3DXVECTOR3 rot, float fWidth, float fDepth);
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	void SetRotation(D3DXVECTOR3 rot) { m_rot = rot; }
	void SetMotion(MOTIONTYPE type, bool bBrend, int nBrendFrame);
	void TrajectoryUpdate(CBasePlayer* pBasePlayer, bool bPause);
	void TrajectoryCreate(CBasePlayer* pBasePlayer);
	void SetColorType(COLORTYPE colType) { m_colorType = colType; SetColor(); }
	COLORTYPE GetColorType(void) { return m_colorType; }
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	D3DXVECTOR3 GetRotation(void) { return m_rot; }
	void Release(void);
	void SetTrajectoryInterval(int nInterval) { m_nTrajectoryInterval = nInterval; }
	static void Generator(void);
	static void SetInterval(int nInterval) { m_nGenerateInterval = nInterval; }
	static void ResetCounter(void);
	static int GetNumAll(void) { return m_nNumAll; }
	static void SetTitle(void);
	static void SetResult(void);

private:
	void SetColor(void);
	void DamageStateManager(void);
	void ColorStateManager(void);
	D3DXVECTOR3	m_pos;				// モデルの位置
	D3DXVECTOR3	m_rot;				// モデルの位置
	D3DXMATRIX m_mtxWorld;			// ワールドマトリックス
	CModel* m_apModel[MODEL_MAX];	// モデルのポインタ
	CMotion* m_pMotion;				// モーション情報
	int m_nNumModel;				// モデル総数
	CShadow* m_pShadow;				// 影情報
	TYPE m_type;					// 種類
	COLORTYPE m_colorType;			// 色ごとの種類
	STATE m_state;					// 状態
	DAMAGESTATE m_damageState;		// ダメージ情報
	int m_nDamageCounter;			// ダメージカウンター
	COLORSTATE m_colorState;		// ダメージ時の色管理
	int m_nColorCounter;			// ダメージ時の色管理カウンター
	int m_nLife;					// 体力
	bool m_bJump;					// ジャンプ状態管理
	D3DXCOLOR m_col;				// 色
	CHoming* m_pHoming;				// ホーミング情報
	bool m_bHoming;					// ホーミング状態[true : 三角形の範囲内 / false : 三角形の範囲外]
	int m_nTrajectoryCounter;		// 軌跡生成間隔カウンター
	int m_nTrajectoryInterval;		// 軌跡生成間隔
	static const char* m_apScriptsName[TYPE_MAX];	// スクリプト名
	static int m_nGenerateInterval;	// 敵生成間隔
	static int m_nGenerateCounter;	// 敵生成カウンター
	static D3DXVECTOR3 m_posNext;	// 次の生成位置
	static int m_nNumAll;			// 総数
};

#endif