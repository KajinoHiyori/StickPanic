//========================================================
// 
// アイテム運搬処理[rightplayer.cpp]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "itemdeliver.h"
#include "camera.h"
#include "input.h"
#include "color.h"
#include "debugproc.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "ObjectX.h"
#include "meshfield.h"
#include "textreader.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "ranking.h"
#include "credit.h"
#include "particle.h"

//=============================
// マクロ定義
//=============================
#define APPEAR_POINT	(4000.0f)	// 出現位置
#define FLOATING		(10.0f)	// 浮遊高度
#define FLOATING_SPEED	(2.0f)		// 浮遊速度
#define DELETE_LINE		(1500.0f)	// 削除高度
#define LIFE_LIGHTNING	(20)		// ライトニング体力
#define LIFE_BOMB		(20)		// ボム体力
#define ROTSPEED		(0.05f)		// 回転速度
#define HOMING_SPEED	(1.5f)		// ホーミング速度
#define HOMING_RADIUS	(200.0f)	// 規定範囲内にプレイヤーが来たらホーミング
#define GET				(50.0f)		// 規定範囲内にプレイヤーが来たら獲得
#define FRAME			(390.0f)	// フレーム処理
#define PARTICLE_LIFE	(10)		// パーティクル寿命
#define GENERATE_SIZE	(50.0f)		// 生成位置のサイズ

//=============================
// 静的メンバ変数宣言
//=============================
int CItemDeliver::m_nNumAll = 0;
const char* CItemDeliver::m_pFileName =
{
	"data\\MODEL\\item\\99_ufo.x",	// UFO[0]
};

//=============================
// コンストラクタ
//=============================
CItemDeliver::CItemDeliver(CObject::PRIORITY priority) : CObjectX(priority)
{
	// 値のクリア
	m_posDest = INIT_D3DVEC3;	// モデルの目的地
	m_state = STATE_DELIVER;	// 状態
	m_nFrame = 0;		// 目的地に着くまでのフレーム数
	m_nCounter = 0;		// 到着までのカウンター
	m_pGeneratorUI = NULL;	// 生成UIへのポインタ
	m_nNumAll++;		// 総数の加算
}

//=============================
// デストラクタ
//=============================
CItemDeliver::~CItemDeliver()
{

}

//=============================
// アイテム運搬生成処理
//=============================
CItemDeliver* CItemDeliver::Create(D3DXVECTOR3 posDest, D3DXVECTOR3 rot, int nFrame, CItem::TYPE type)
{
	CItemDeliver* pItemDeliver = NULL;	// オブジェクトへのポインタを用意
	if (pItemDeliver == NULL)
	{ // NULLが設定できている場合
		pItemDeliver = new CItemDeliver;
		if (pItemDeliver != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pItemDeliver->Init(posDest, rot, nFrame, type);

			return pItemDeliver;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CItemDeliver::Init(D3DXVECTOR3 posDest, D3DXVECTOR3 rot, int nFrame, CItem::TYPE type)
{
	// 目的地を設定
	m_posDest = posDest;

	// フィールド外周上に生成
	D3DXVECTOR3 pos = INIT_D3DVEC3;
	float fRot = atan2f(posDest.x, posDest.z);	// 角度設定
	fRot = AngleNormalize(fRot);
	pos.x = APPEAR_POINT * sinf(fRot);	// 円周上に補正
	pos.z = APPEAR_POINT * cosf(fRot);	// 円周上に補正 

	// モデルを用意
	CObjectX::Init(pos, rot, m_pFileName);
	// 種類設定
	SetType(TYPE_ITEMDELIVER);
	
	// 情報設定
	m_state = STATE_DELIVER;
	m_nFrame = nFrame;

	// 生成UIの用意
	switch (type)
	{
	case CItem::TYPE_RECOVER:	// 回復
		m_pGeneratorUI = CGeneratorUI::Create(CGeneratorUI::TYPE_RECOVER, m_posDest, INIT_D3DVEC3, GENERATE_SIZE, GENERATE_SIZE);
		break;

	case CItem::TYPE_STAR:	// 無敵
		m_pGeneratorUI = CGeneratorUI::Create(CGeneratorUI::TYPE_STAR, m_posDest, INIT_D3DVEC3, GENERATE_SIZE, GENERATE_SIZE);
		break;
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CItemDeliver::Uninit(void)
{
	// オブジェクト破棄
	CObjectX::Uninit();

	// 生成UIを破棄
	m_pGeneratorUI = NULL;

	// 総数の減算
	m_nNumAll--;
}

//=============================
// 更新処理
//=============================
void CItemDeliver::Update(void)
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

	case CScene::MODE_RANKING:	// ランキング

		break;

	case CScene::MODE_CREDIT:	// クレジット
		break;
	}
}

//=============================
// 描画処理
//=============================
void CItemDeliver::Draw(void)
{
	// アイテム運搬の描画
	CObjectX::Draw();
}

//=============================
// チュートリアル処理
//=============================
void CItemDeliver::UpdateTutorial(void)
{
	// 現在地の取得
	D3DXVECTOR3 pos = CObjectX::GetPosition();
	D3DXVECTOR3 rot = CObjectX::GetRotation();

	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CTutorial* pTutorial = static_cast<CTutorial*>(pScene);

	// 自動回転
	rot.y -= ROTSPEED;
	rot.y = AngleNormalize(rot.y);
	CObjectX::SetRotation(rot);

	if (pTutorial->GetState() == CTutorial::STATE_CLEAR || pTutorial->GetState() == CTutorial::STATE_LOSER || m_pGeneratorUI == NULL)
	{ // 終了状態で早期リターン
		return;
	}

	// デバッグ表示
	CDebugProc* pDebugProc = CManager::GetDebugProc();

	// オブジェクト3Dとの当たり判定
	CMeshField* pMeshField = pTutorial->GetMeshField();
	float fHeight = pMeshField->GetHeight(pos);
	pos.y += FLOATING;	// 浮かせる
	float fRate = 0.0f;	// 処理の進行割合を格納
	float fDiffKey = 0.0f;	// 差分を格納

	// 状態によって判定切り替え
	switch (m_state)
	{
	case STATE_DELIVER:	// 運搬中
		m_nCounter++;	// カウンターを加算
		fRate = (float)m_nCounter / (float)m_nFrame;	// 処理の進んだ割合を計算
		fDiffKey = m_posDest.x - pos.x;
		pos.x = pos.x + fDiffKey * fRate;	// X位置更新
		fDiffKey = m_posDest.z - pos.z;
		pos.z = pos.z + fDiffKey * fRate;	// X位置更新
		if (fRate >= 1.0f)
		{
			pos.x = m_posDest.x;
			pos.z = m_posDest.z;
		}
		break;

	case STATE_RETURN:	// 帰還中
		pos.y += FLOATING_SPEED;
		break;
	}

	// 位置更新
	SetPosition(pos);

	// 生成UIの位置更新
	m_pGeneratorUI->SetPosition(m_posDest, INIT_D3DVEC3, pScene);
}

//=============================
// ゲーム処理
//=============================
void CItemDeliver::UpdateGame(void)
{
	// 現在地の取得
	D3DXVECTOR3 pos = CObjectX::GetPosition();
	D3DXVECTOR3 rot = CObjectX::GetRotation();

	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CGame* pGame = static_cast<CGame*>(pScene);

	// 自動回転
	rot.y -= ROTSPEED;
	rot.y = AngleNormalize(rot.y);
	CObjectX::SetRotation(rot);

	if (pGame->GetState() == CGame::STATE_CLEAR || pGame->GetState() == CGame::STATE_LOSER || m_pGeneratorUI == NULL || pGame->GetEneblePause() == true)
	{ // 終了状態で早期リターン
		return;
	}

	// デバッグ表示
	CDebugProc* pDebugProc = CManager::GetDebugProc();

	// オブジェクト3Dとの当たり判定
	CMeshField* pMeshField = pGame->GetMeshField();
	float fHeight = pMeshField->GetHeight(pos);
	pos.y += FLOATING;	// 浮かせる
	float fRate = 0.0f;	// 処理の進行割合を格納
	float fDiffKey = 0.0f;	// 差分を格納

	// 状態によって判定切り替え
	switch (m_state)
	{
	case STATE_DELIVER:	// 運搬中
		m_nCounter++;	// カウンターを加算
		fRate = (float)m_nCounter / (float)m_nFrame;	// 処理の進んだ割合を計算
		fDiffKey = m_posDest.x - pos.x;
		pos.x = pos.x + fDiffKey * fRate;	// X位置更新
		fDiffKey = m_posDest.z - pos.z;
		pos.z = pos.z + fDiffKey * fRate;	// X位置更新
		if (fRate >= 1.0f)
		{
			pos.x = m_posDest.x;
			pos.z = m_posDest.z;
		}
		break;

	case STATE_RETURN:	// 帰還中
		pos.y += FLOATING_SPEED;
		break;
	}

	// 位置更新
	SetPosition(pos);

	// 生成UIの位置更新
	m_pGeneratorUI->SetPosition(m_posDest, INIT_D3DVEC3, pScene);
}