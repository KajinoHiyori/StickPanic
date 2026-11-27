//========================================================
// 
// 攻撃切り替えエリア処理[induction.h]
// Author : Kajino Hiyori _Create2026/09/01
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "induction.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "player_protocol.h"
#include "debugproc.h"
#include "renderer.h"
#include "manager.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "particle.h"
#include "meshcylinder.h"
#include "generatorUI.h"

//=============================
// マクロ定義
//=============================
#define DELIVER				(120)		// アイテム運搬時間
#define DELIVER_HEIGHT		(-50.0f)	// 運搬時の高度変更
#define LIFE_LIGHTNING		(20)		// ライトニング体力
#define LIFE_BOMB			(20)		// ボム体力
#define LIFE_RECOVER		(100)		// 回復体力
#define LIFE_STAR			(100)		// 無敵体力
#define ROTSPEED			(0.05f)		// 回転速度
#define CORRECTION_MOVE		(0.1f)		// 移動の減衰係数
#define HOMING_SPEED		(1.5f)		// ホーミング速度
#define HOMING_RADIUS		(200.0f)	// 規定範囲内にプレイヤーが来たらホーミング
#define HOMING_HEIGHT		(250.0f)	// 規定高度内にプレイヤーが来たらホーミング
#define GET					(50.0f)		// 規定範囲内にプレイヤーが来たら獲得
#define GET_HEIGHT			(150.0f)	// 規定高度内にプレイヤーが来たら獲得
#define FRAME				(390.0f)	// フレーム処理
#define PARTICLE_LIFE		(20)		// パーティクル寿命
#define RECOVER_POWER		(15)		// 回復量
#define CHANGECOLOR			(0.05f)		// 色の変更幅
#define WAVE				(10)		// 波の幅
#define COLLISION_SIZE		(30.0f)		// 当たり判定追加サイズ

//=============================
// 静的メンバ変数宣言
//=============================
int CInduction::m_nNumAll = 0;

//=============================
// コンストラクタ
//=============================
CInduction::CInduction(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_pos = INIT_D3DVEC3;
	m_col = COLOR_WHITE;	// 色
	m_type = TYPE_CYAN;	// 種類
	m_fRadius = 0.0f;	// 半径
	m_fHeight = 0.0f;	// 高度
	m_pCylinder = NULL;	// シリンダー情報
	m_nNumAll++;	// 総数の加算
}

//=============================
// デストラクタ
//=============================
CInduction::~CInduction()
{

}

//=============================
// 生成処理
//=============================
CInduction* CInduction::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type, float fRadius, float fHeight)
{
	CInduction* pInduction = NULL;	// オブジェクトへのポインタを用意
	if (pInduction == NULL)
	{ // NULLが設定できている場合
		pInduction = new CInduction;
		if (pInduction != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pInduction->Init(pos, rot, type, fRadius, fHeight);

			return pInduction;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CInduction::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type, float fRadius, float fHeight)
{
	m_pos = pos;	// 位置
	m_type = type;	// 種類

	// 種類に応じて色を変更
	switch (m_type)
	{
	case TYPE_CYAN:	// 水色
		m_col = COLOR_CYAN;
		break;

	case TYPE_ORANGE:	// オレンジ
		m_col = COLOR_ORANGE;
		break;

	case TYPE_YELLOW:	// 黄色
		m_col = COLOR_YELLOW;
		break;

	case TYPE_RED:	// 赤
		m_col = COLOR_RED;
		break;
	}

	m_fRadius = fRadius;	// 半径
	m_fHeight = fHeight;	// 高度
	m_pCylinder = CMeshCylinder::Create(pos, INIT_D3DVEC3, m_col, m_fRadius, m_fHeight, WAVE);	// シリンダー情報
	// 種類設定
	SetType(TYPE_INDUCTION);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CInduction::Uninit(void)
{
	// シリンダー破棄
	m_pCylinder = NULL;

	// 総数の減算
	m_nNumAll--;
}

//=============================
// 更新処理
//=============================
void CInduction::Update(void)
{
}

//=============================
// 描画処理
//=============================
void CInduction::Draw(void)
{
	
}

//=============================
// 破棄
//=============================
void CInduction::Release(void)
{
	// 自身の破棄
	CObject::Release();

	// シリンダー破棄
	if (m_pCylinder != NULL)
	{
		m_pCylinder->Release();
	}
}

//=============================
// 切り替え処理
//=============================
bool CInduction::Collision(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer)
{
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();	// Lの位置
	float fDistanceLeft = sqrtf((posLeft.x - m_pos.x) * (posLeft.x - m_pos.x) + (posLeft.z - m_pos.z) * (posLeft.z - m_pos.z));			// Lとエリアとの距離
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();	// Rの位置
	float fDistanceRight = sqrtf((posRight.x - m_pos.x) * (posRight.x - m_pos.x) + (posRight.z - m_pos.z) * (posRight.z - m_pos.z));	// Rとエリアとの距離
	
	switch (m_type)
	{
	case TYPE_CYAN:	// 水色
		if (fDistanceLeft <= m_fRadius + COLLISION_SIZE)
		{ // Lplayerの場合
			return true;
		}
		break;

	case TYPE_ORANGE:	// オレンジ
		if (fDistanceRight <= m_fRadius + COLLISION_SIZE)
		{ // Rplayerの場合
			return true;
		}
		break;

	case TYPE_RED:	// 赤
		if (fDistanceLeft <= m_fRadius + COLLISION_SIZE && fDistanceRight <= m_fRadius + COLLISION_SIZE)
		{ // LR共に中にいる
			return true;
		}
		break;

	case TYPE_YELLOW:	// 黄色
		return false;
		break;
	}
	return false;
}

//=============================
// 切り替え処理
//=============================
CInduction::AREA_IN CInduction::CollisionYellow(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer)
{
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();	// Lの位置
	float fDistanceLeft = sqrtf((posLeft.x - m_pos.x) * (posLeft.x - m_pos.x) + (posLeft.z - m_pos.z) * (posLeft.z - m_pos.z));			// Lとエリアとの距離
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();	// Rの位置
	float fDistanceRight = sqrtf((posRight.x - m_pos.x) * (posRight.x - m_pos.x) + (posRight.z - m_pos.z) * (posRight.z - m_pos.z));	// Rとエリアとの距離
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();	// Bの位置
	float fDistanceBase = sqrtf((posBase.x - m_pos.x) * (posBase.x - m_pos.x) + (posBase.z - m_pos.z) * (posBase.z - m_pos.z));		// Bとエリアとの距離
	
	if ((fDistanceLeft <= m_fRadius + COLLISION_SIZE || fDistanceRight <= m_fRadius + COLLISION_SIZE) && fDistanceBase > m_fRadius + COLLISION_SIZE)
	{ // LRのどちらかがエリアにいる&&Bが中に以内
		return AREAIN_LR;
	}
	else if (fDistanceLeft <= m_fRadius + COLLISION_SIZE && fDistanceRight <= m_fRadius + COLLISION_SIZE && fDistanceBase <= m_fRadius + COLLISION_SIZE)
	{ // 全員中にいる
		return AREAIN_ALL;
	}
	else if (fDistanceLeft > m_fRadius + COLLISION_SIZE && fDistanceRight > m_fRadius + COLLISION_SIZE && fDistanceBase <= m_fRadius + COLLISION_SIZE)
	{ // Bのみ中にいる
		return AREAIN_BASE;
	}

	return AREAIN_NONE;
}