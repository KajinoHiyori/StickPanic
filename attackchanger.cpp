//========================================================
// 
// 攻撃切り替えエリア処理[attackchanger.h]
// Author : Kajino Hiyori _Create2026/07/24
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "attackchanger.h"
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
int CAttackChanger::m_nNumAll = 0;

//=============================
// コンストラクタ
//=============================
CAttackChanger::CAttackChanger(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_pos = INIT_D3DVEC3;
	m_col = COLOR_WHITE;	// 色
	m_type = TYPE_GREEN;	// 種類
	m_fRadius = 0.0f;	// 半径
	m_fHeight = 0.0f;	// 高度
	m_pCylinder = NULL;	// シリンダー情報
	m_nNumAll++;	// 総数の加算
}

//=============================
// デストラクタ
//=============================
CAttackChanger::~CAttackChanger()
{

}

//=============================
// 生成処理
//=============================
CAttackChanger* CAttackChanger::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type, float fRadius, float fHeight)
{
	CAttackChanger* pAttackChanger = NULL;	// オブジェクトへのポインタを用意
	if (pAttackChanger == NULL)
	{ // NULLが設定できている場合
		pAttackChanger = new CAttackChanger;
		if (pAttackChanger != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pAttackChanger->Init(pos, rot, type, fRadius, fHeight);

			return pAttackChanger;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CAttackChanger::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type, float fRadius, float fHeight)
{
	m_pos = pos;	// 位置
	m_type = type;	// 種類

	// 種類に応じて色を変更
	switch (m_type)
	{
	case TYPE_GREEN:	// 緑
		m_col = COLOR_GREENENEMY;
		break;

	case TYPE_VIOLET:	// 紫
		m_col = COLOR_VIOLETENEMY;
		break;
	}
	m_fRadius = fRadius;	// 半径
	m_fHeight = fHeight;	// 高度
	m_pCylinder = CMeshCylinder::Create(pos, INIT_D3DVEC3, m_col, m_fRadius, m_fHeight, WAVE);	// シリンダー情報
	// 種類設定
	SetType(TYPE_ATTACKCHANGER);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CAttackChanger::Uninit(void)
{
	// シリンダー破棄
	m_pCylinder = NULL;

	// 総数の減算
	m_nNumAll--;
}

//=============================
// 更新処理
//=============================
void CAttackChanger::Update(void)
{
	// シーン情報を取得
	CScene::MODE mode = CManager::GetMode();

	// シーンごとに処理を分割
	switch (mode)
	{
	case CScene::MODE_TITLE:	// タイトル

		break;

	case CScene::MODE_TUTORIAL:	// チュートリアル
		// チュートリアル処理
		UpdateTutorial();
		break;

	case CScene::MODE_GAME:		// ゲーム
		// ゲーム処理
		UpdateGame();
		break;

	case CScene::MODE_RESULT:	// リザルト

		break;
	}
}

//=============================
// 描画処理
//=============================
void CAttackChanger::Draw(void)
{
	
}

//=============================
// 破棄
//=============================
void CAttackChanger::Release(void)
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
void CAttackChanger::Changer(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer)
{
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();	// Lの位置
	float fDistanceLeft = sqrtf((posLeft.x - m_pos.x) * (posLeft.x - m_pos.x) + (posLeft.z - m_pos.z) * (posLeft.z - m_pos.z));	// Lとエリアとの距離
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();	// Rの位置
	float fDistanceRight = sqrtf((posRight.x - m_pos.x) * (posRight.x - m_pos.x) + (posRight.z - m_pos.z) * (posRight.z - m_pos.z));	// Rとエリアとの距離

																																		// 範囲内にいる場合攻撃状態を変更
	if (fDistanceLeft <= m_fRadius + COLLISION_SIZE)
	{ // Lplayerの場合
		pLeftPlayer->SetAttackType((CLeftPlayer::ATTACKTYPE)m_type);
	}
	if (fDistanceRight <= m_fRadius + COLLISION_SIZE)
	{ // Rplayerの場合
		pRightPlayer->SetAttackType((CRightPlayer::ATTACKTYPE)m_type);
	}
}

//=============================
// チュートリアル処理
//=============================
void CAttackChanger::UpdateTutorial(void)
{
	// シーン情報取得
	CTutorial* pTutorial = static_cast<CTutorial*>(CManager::GetScene());

	// プレイヤー情報の取得
	CLeftPlayer* pLeftPlayer = pTutorial->GetLeftPlayer();
	CRightPlayer* pRightPlayer = pTutorial->GetRightPlayer();

	if (pLeftPlayer != NULL && pRightPlayer != NULL)
	{
		// 切り替え処理
		Changer(pLeftPlayer, pRightPlayer);
	}
}

//=============================
// ゲーム処理
//=============================
void CAttackChanger::UpdateGame(void)
{
	// シーン情報取得
	CGame* pGame = static_cast<CGame*>(CManager::GetScene());

	// プレイヤー情報の取得
	CLeftPlayer* pLeftPlayer = pGame->GetLeftPlayer();
	CRightPlayer* pRightPlayer = pGame->GetRightPlayer();

	if (pLeftPlayer != NULL && pRightPlayer != NULL)
	{
		// 切り替え処理
		Changer(pLeftPlayer, pRightPlayer);
	}
}