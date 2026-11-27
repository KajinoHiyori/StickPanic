//========================================================
// 
// アイテム処理[rightplayer.cpp]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "item.h"
#include "itemdeliver.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "player_protocol.h"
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
#include "sound.h"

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
#define FRAME				(240.0f)	// フレーム処理
#define PARTICLE_LIFE		(20)		// パーティクル寿命
#define RECOVER_POWER		(15)		// 回復量
#define CHANGECOLOR			(0.05f)		// 色の変更幅

//=============================
// 静的メンバ変数宣言
//=============================
int CItem::m_nNumAll = 0;
int CItem::m_nGenerateInterval = 0;	// 生成間隔
int CItem::m_nGenerateCounter = 0;		// 生成カウンター
const char* CItem::m_apFileName[] =
{
	"data\\MODEL\\item\\02_recover.x",		// 回復[0]
	"data\\MODEL\\item\\03_star.x",			// 無敵[1]
};

//=============================
// コンストラクタ
//=============================
CItem::CItem(CObject::PRIORITY priority) : CObjectX(priority)
{
	// 値のクリア
	m_move = INIT_D3DVEC3;		// 移動量
	m_posDest = INIT_D3DVEC3;	// モデルの目的地
	m_rotDest = INIT_D3DVEC3;	// モデルの目的の向き
	m_fCntFrame = 0.0f;	// 処理フレーム
	m_type = TYPE_NONE;	// 種類
	m_state = STATE_FIELD;	// 状態
	m_homing = HOMING_NONE;	// 追従対象を管理
	m_colorChenger = COLORCHANGER_NONE;	// 色の自動変更
	m_nLife = 0;	// 体力
	m_pItemDeliver = NULL;	// アイテム運搬情報
	m_col = COLOR_WHITE;
	m_nNumAll++;	// 総数の加算
}

//=============================
// デストラクタ
//=============================
CItem::~CItem()
{

}

//=============================
// アイテム生成処理
//=============================
CItem* CItem::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type, STATE state)
{
	CItem* pItem = NULL;	// オブジェクトへのポインタを用意
	if (pItem == NULL)
	{ // NULLが設定できている場合
		pItem = new CItem;
		if (pItem != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pItem->Init(pos, rot, type, state);

			return pItem;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CItem::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type, STATE state)
{
	// 初期化
	m_rotDest = rot;
	m_type = type;
	m_state = state;
	m_fCntFrame = 0.0f;
	m_posDest = pos;
	m_colorChenger = COLORCHANGER_NONE;
	m_col = COLOR_WHITE;

	// 体力設定
	switch (m_type)
	{
	case TYPE_RECOVER:	// 回復
		m_nLife = LIFE_RECOVER;
		m_pItemDeliver = CItemDeliver::Create(pos, rot, DELIVER, m_type);
		break;

	case TYPE_STAR:	// 無敵
		m_nLife = LIFE_STAR;
		m_pItemDeliver = CItemDeliver::Create(pos, rot, DELIVER, m_type);
		m_colorChenger = ADDBLUE;
		m_col = COLOR_RED;
		break;
	}
	
	D3DXVECTOR3 posCreate = m_pItemDeliver->GetPosition();

	// モデルを用意
	CObjectX::Init(posCreate, rot, m_apFileName[type]);
	// 種類設定
	SetType(TYPE_ITEM);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CItem::Uninit(void)
{
	// オブジェクト破棄
	CObjectX::Uninit();

	// アイテム運搬情報を破棄
	m_pItemDeliver = NULL;

	// 総数の減算
	m_nNumAll--;
}

//=============================
// 更新処理
//=============================
void CItem::Update(void)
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

	if (m_type == TYPE_STAR)
	{ // 無敵の場合、色変更を行う
		ColorChanger();
	}
}

//=============================
// 描画処理
//=============================
void CItem::Draw(void)
{
	// アイテムの描画
	CObjectX::Draw();
}

//=============================
// 体力減少処理
//=============================
void CItem::DisLife(int nAttack)
{
	// 体力を減らす
	m_nLife -= nAttack;

	if (m_nLife <= 0)
	{ // 体力が尽きた
		// 自身の破棄
		Release();
	}
}

//=============================
// アイテム生成処理
//=============================
void CItem::Generator(void)
{
	m_nGenerateCounter++;	// 敵生成間隔のカウントアップ
	if (m_nGenerateInterval < m_nGenerateCounter)
	{ // 規定フレーム経過
		m_nGenerateCounter = 0;

		// 種類のランダム化
		TYPE type = (TYPE)(rand() % (int)CItem::TYPE_MAX);
		// 目的位置のランダム化
		D3DXVECTOR3 posDest = GENERATOR;

		// アイテムの生成
		switch (type)
		{
		case CItem::TYPE_RECOVER:	// RECOVER
			CItem::Create(posDest, INIT_D3DVEC3, CItem::TYPE_RECOVER, CItem::STATE_DELIVER);
			break;

		case CItem::TYPE_STAR:	// STAR
			CItem::Create(posDest, INIT_D3DVEC3, CItem::TYPE_STAR, CItem::STATE_DELIVER);
			break;
		}
	}
}

//=============================
// アイテム生成処理のクリア
//=============================
void CItem::ResetCounter(void)
{
	m_nGenerateCounter = 0;
}

//=============================
// アイテムの破棄
//=============================
void CItem::Release(void)
{
	// 自身の破棄
	CObject::Release();
	if (m_pItemDeliver != NULL)
	{
		m_pItemDeliver->Release();	// アイテム運搬の破棄
		m_pItemDeliver = NULL;
	}
}

//=============================
// 運搬時の更新処理
//=============================
void CItem::UpdateDeliver(void)
{
	// 自身の情報取得
	D3DXVECTOR3 pos = CObjectX::GetPosition();

	pos = m_pItemDeliver->GetPosition();	// アイテム運搬の位置に合わせる
	pos.y += DELIVER_HEIGHT;	// 高度を変更
	if (pos.x == m_posDest.x && pos.z == m_posDest.z)
	{ // 目的地に到着
		m_state = STATE_FALLING;	// ステータスを落下に更新
		m_pItemDeliver->SetState(CItemDeliver::STATE_RETURN);
	}

	// 位置更新
	CObjectX::SetPosition(pos);
}

//=============================
// 落下時の更新処理
//=============================
void CItem::UpdateFalling(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CMeshField* pMeshField)
{
	// 自身の情報取得
	D3DXVECTOR3 pos = CObjectX::GetPosition();

	// 各プレイヤー情報
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	float fDistanceBase = sqrtf(((pos.x - posBase.x) * (pos.x - posBase.x)) + ((pos.z - posBase.z) * (pos.z - posBase.z)));
	float fHeightBase = pos.y - posBase.y;	// Bplayerとの高度差
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	float fDistanceLeft = sqrtf(((pos.x - posLeft.x) * (pos.x - posLeft.x)) + ((pos.z - posLeft.z) * (pos.z - posLeft.z)));
	float fHeightLeft = pos.y - posLeft.y;	// Lplayerとの高度差
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();
	float fDistanceRight = sqrtf(((pos.x - posRight.x) * (pos.x - posRight.x)) + ((pos.z - posRight.z) * (pos.z - posRight.z)));
	float fHeightRight = pos.y - posRight.y;	// Rplayerとの高度差

	if (pos.y <= pMeshField->GetHeight(pos))
	{ // 地面に埋まらないように設定
		pos.y = pMeshField->GetHeight(pos);
		m_state = STATE_FIELD;	// フィールド上に設定
		m_pItemDeliver->Release();	// アイテム運搬の破棄
		m_pItemDeliver = NULL;
	}

	// ホーミング設定
	if (fDistanceLeft < HOMING_RADIUS && fHeightLeft < HOMING_HEIGHT)
	{ // 左でホーミング範囲に到達
		m_state = STATE_HOMING;	// ホーミング状態に設定
		m_homing = HOMING_LEFT;	// 左に追従
		m_posDest = posLeft;
		m_fCntFrame = 0.0f;	// 処理フレーム
	}
	else if (fDistanceRight < HOMING_RADIUS && fHeightRight < HOMING_HEIGHT)
	{ // 右でホーミング範囲に到達
		m_state = STATE_HOMING;	// ホーミング状態に設定
		m_homing = HOMING_RIGHT;	// 右に追従
		m_posDest = posRight;
		m_fCntFrame = 0.0f;	// 処理フレーム
	}
	else if (fDistanceBase < HOMING_RADIUS && fHeightBase < HOMING_HEIGHT && m_type == TYPE_RECOVER)
	{ // 基点でホーミング範囲に到達&&回復アイテム
		// 回復じゃない場合は処理を行わない
		m_state = STATE_HOMING;	// ホーミング状態に設定
		m_homing = HOMING_BASE;	// 基点に追従
		m_posDest = posBase;
		m_fCntFrame = 0.0f;	// 処理フレーム
	}

	// 位置更新
	CObjectX::SetPosition(pos);
}

//=============================
// フィールド上待機時の更新処理
//=============================
void CItem::UpdateField(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CMeshField* pMeshField)
{
	// 自身の情報取得
	D3DXVECTOR3 pos = CObjectX::GetPosition();

	// 各プレイヤー情報
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	float fDistanceBase = sqrtf(((pos.x - posBase.x) * (pos.x - posBase.x)) + ((pos.z - posBase.z) * (pos.z - posBase.z)));
	float fHeightBase = pos.y - posBase.y;	// Bplayerとの高度差
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	float fDistanceLeft = sqrtf(((pos.x - posLeft.x) * (pos.x - posLeft.x)) + ((pos.z - posLeft.z) * (pos.z - posLeft.z)));
	float fHeightLeft = pos.y - posLeft.y;	// Lplayerとの高度差
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();
	float fDistanceRight = sqrtf(((pos.x - posRight.x) * (pos.x - posRight.x)) + ((pos.z - posRight.z) * (pos.z - posRight.z)));
	float fHeightRight = pos.y - posRight.y;	// Rplayerとの高度差

	// ホーミング設定
	if (fDistanceLeft < HOMING_RADIUS && fHeightLeft < HOMING_HEIGHT)
	{ // 左でホーミング範囲に到達
		m_state = STATE_HOMING;	// ホーミング状態に設定
		m_homing = HOMING_LEFT;	// 左に追従
		m_posDest = posLeft;
		m_fCntFrame = 0.0f;	// 処理フレーム
	}
	else if (fDistanceRight < HOMING_RADIUS && fHeightRight < HOMING_HEIGHT)
	{ // 右でホーミング範囲に到達
		m_state = STATE_HOMING;	// ホーミング状態に設定
		m_homing = HOMING_RIGHT;	// 右に追従
		m_posDest = posRight;
		m_fCntFrame = 0.0f;	// 処理フレーム
	}
	else if (fDistanceBase < HOMING_RADIUS && fHeightBase < HOMING_HEIGHT && (m_type == TYPE_RECOVER || m_type == TYPE_STAR))
	{ // 基点でホーミング範囲に到達
		// 回復じゃない場合は処理を行わない
		m_state = STATE_HOMING;	// ホーミング状態に設定
		m_homing = HOMING_BASE;	// 基点に追従
		m_posDest = posBase;
		m_fCntFrame = 0.0f;	// 処理フレーム
	}
	pos.y = pMeshField->GetHeight(pos);

	// 位置更新
	CObjectX::SetPosition(pos);
}

//=============================
// 追従時の更新処理
//=============================
void CItem::UpdateHoming(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CMeshField* pMeshField)
{
	// 自身の情報取得
	D3DXVECTOR3 pos = CObjectX::GetPosition();

	// 各プレイヤー情報
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	float fDistanceBase = sqrtf(((pos.x - posBase.x) * (pos.x - posBase.x)) + ((pos.z - posBase.z) * (pos.z - posBase.z)));
	float fHeightBase = pos.y - posBase.y;	// Bplayerとの高度差
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	float fDistanceLeft = sqrtf(((pos.x - posLeft.x) * (pos.x - posLeft.x)) + ((pos.z - posLeft.z) * (pos.z - posLeft.z)));
	float fHeightLeft = pos.y - posLeft.y;	// Lplayerとの高度差
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();
	float fDistanceRight = sqrtf(((pos.x - posRight.x) * (pos.x - posRight.x)) + ((pos.z - posRight.z) * (pos.z - posRight.z)));
	float fHeightRight = pos.y - posRight.y;	// Rplayerとの高度差

	m_fCntFrame++;
	float fRate = m_fCntFrame / FRAME;
	float fDiffX = 0.0f;
	float fDiffZ = 0.0f;

	// 追従対象に応じて処理を変更
	switch (m_homing)
	{
	case HOMING_LEFT:	// Lplayer
		// 目的地取得
		m_posDest = posLeft;
		fDiffX = m_posDest.x - pos.x;
		pos.x = pos.x + fDiffX * fRate;
		fDiffZ = m_posDest.z - pos.z;
		pos.z = pos.z + fDiffZ * fRate;

		if (fDistanceLeft < GET && fHeightLeft < GET_HEIGHT)
		{ // 獲得範囲内
			// 攻撃方法を変更
			if (m_type == TYPE_RECOVER)
			{ // 回復アイテム
				pLeftPlayer->Recover(RECOVER_POWER);
				CParticle::Create(posLeft, CParticle::TYPE_RECOVER, COLOR_GREEN, PARTICLE_LIFE);
				CManager::GetSound()->Play(CSound::SE_RECOVER_L);
			}
			else if (m_type == TYPE_STAR)
			{ // 無敵アイテム
				pLeftPlayer->SetState(CLeftPlayer::DAMAGESTATE_STAR, STAR_TIME);
				CManager::GetSound()->Play(CSound::SE_INVINCIBLE_L);
				CParticle::Create(posLeft, CParticle::TYPE_RANDCOL, COLOR_WHITE, PARTICLE_LIFE);
			}
			else
			{
				pLeftPlayer->SetAttackType(static_cast<CLeftPlayer::ATTACKTYPE>(m_type));
			}
			// 自分自身の破棄
			Release();
		}
		break;

	case HOMING_RIGHT:	// Rplayer
		m_posDest = posRight;
		fDiffX = m_posDest.x - pos.x;
		pos.x = pos.x + fDiffX * fRate;
		fDiffZ = m_posDest.z - pos.z;
		pos.z = pos.z + fDiffZ * fRate;

		if (fDistanceRight < GET && fHeightRight < GET_HEIGHT)
		{ // 獲得範囲内
			if (m_type == TYPE_RECOVER)
			{ // 回復アイテム
				pRightPlayer->Recover(RECOVER_POWER);
				CParticle::Create(posRight, CParticle::TYPE_RECOVER, COLOR_GREEN, PARTICLE_LIFE);
				CManager::GetSound()->Play(CSound::SE_RECOVER_R);
			}
			else if (m_type == TYPE_STAR)
			{ // 無敵アイテム
				pRightPlayer->SetState(CRightPlayer::DAMAGESTATE_STAR, STAR_TIME);
				CManager::GetSound()->Play(CSound::SE_INVINCIBLE_R);
				CParticle::Create(posRight, CParticle::TYPE_RANDCOL, COLOR_WHITE, PARTICLE_LIFE);
			}
			else
			{
				// 攻撃方法を変更
				pRightPlayer->SetAttackType(static_cast<CRightPlayer::ATTACKTYPE>(m_type));
			}
			// 自分自身の破棄
			Release();
		}
		break;

	case HOMING_BASE:	// Bplayer
		m_posDest = posBase;
		fDiffX = m_posDest.x - pos.x;
		pos.x = pos.x + fDiffX * fRate;
		fDiffZ = m_posDest.z - pos.z;
		pos.z = pos.z + fDiffZ * fRate;

		if (fDistanceBase < GET && fHeightBase < GET_HEIGHT)
		{ // 獲得範囲内
			if (m_type == TYPE_RECOVER)
			{ // 回復アイテム
				pBasePlayer->Recover(RECOVER_POWER);
				CParticle::Create(posBase, CParticle::TYPE_RECOVER, COLOR_GREEN, PARTICLE_LIFE);
				CManager::GetSound()->Play(CSound::SE_RECOVER_B);
			}
			else if (m_type == TYPE_STAR)
			{ // 無敵アイテム
				pBasePlayer->SetState(CBasePlayer::DAMAGESTATE_STAR, STAR_TIME);
				CParticle::Create(posBase, CParticle::TYPE_RANDCOL, COLOR_WHITE, PARTICLE_LIFE);
				CManager::GetSound()->Play(CSound::SE_INVINCIBLE_B);
			}
			// 自分自身の破棄
			Release();
		}
		break;
	}

	if (pos.y <= pMeshField->GetHeight(pos))
	{ // 地面に埋まらないように設定
		pos.y = pMeshField->GetHeight(pos);
	}

	// 位置更新
	CObjectX::SetPosition(pos);
}

//=============================
// 汎用的な更新処理
//=============================
void CItem::GenericUpdate(void)
{
	// 自身の情報取得
	D3DXVECTOR3 pos = CObjectX::GetPosition();

	// 重力
	m_move.y -= GRAVITY;

	// 位置の更新
	pos += m_move;

	// 移動量の更新
	m_move.x += (0.0f - m_move.x) * CORRECTION_MOVE;
	m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;
	m_move.z += (0.0f - m_move.z) * CORRECTION_MOVE;

	// 位置更新
	CObjectX::SetPosition(pos);
}

//=============================
// チュートリアル処理
//=============================
void CItem::UpdateTutorial(void)
{
	// 現在地の取得
	D3DXVECTOR3 pos = CObjectX::GetPosition();
	D3DXVECTOR3 rot = CObjectX::GetRotation();

	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CTutorial* pTutorial = static_cast<CTutorial*>(pScene);

	// 自動回転
	rot.y += ROTSPEED;
	CObjectX::SetRotation(rot);

	if (pTutorial->GetState() == CTutorial::STATE_CLEAR || pTutorial->GetState() == CTutorial::STATE_LOSER)
	{ // 終了状態で早期リターン
		return;
	}

	// Lplayer情報の取得
	CLeftPlayer* pLeftPlayer = pTutorial->GetLeftPlayer();	// Lplayer
	// Rplayer情報の取得
	CRightPlayer* pRightPlayer = pTutorial->GetRightPlayer();	// Rplayer
	// Bplayer情報の取得
	CBasePlayer* pBasePlayer = pTutorial->GetBasePlayer();	// Bplayer

	// メッシュフィールド情報
	CMeshField* pMeshField = pTutorial->GetMeshField();

	// 状態によって判定切り替え
	switch (m_state)
	{
	case STATE_DELIVER:	// 運搬中
		// 運搬時の更新処理
		UpdateDeliver();
		break;

	case STATE_FALLING:	// 落下中
		// 落下中の更新処理
		UpdateFalling(pLeftPlayer, pRightPlayer, pBasePlayer, pMeshField);
		break;

	case STATE_FIELD:	// フィールド上待機
		// フィールド上待機中の更新処理
		UpdateField(pLeftPlayer, pRightPlayer, pBasePlayer, pMeshField);
		break;

	case STATE_HOMING:	// 追尾
		// 追尾時の更新処理
		UpdateHoming(pLeftPlayer, pRightPlayer, pBasePlayer, pMeshField);
		break;
	}

	// 汎用的な当たり判定
	GenericUpdate();
}

//=============================
// ゲーム処理
//=============================
void CItem::UpdateGame(void)
{
	// 現在地の取得
	D3DXVECTOR3 pos = CObjectX::GetPosition();
	D3DXVECTOR3 rot = CObjectX::GetRotation();

	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CGame* pGame = static_cast<CGame*>(pScene);

	// 自動回転
	rot.y += ROTSPEED;
	CObjectX::SetRotation(rot);

	if (pGame->GetState() == CGame::STATE_CLEAR || pGame->GetState() == CGame::STATE_LOSER || pGame->GetEneblePause() == true)
	{ // 終了状態で早期リターン
		return;
	}

	// Lplayer情報の取得
	CLeftPlayer* pLeftPlayer = pGame->GetLeftPlayer();	// Lplayer
	// Rplayer情報の取得
	CRightPlayer* pRightPlayer = pGame->GetRightPlayer();	// Rplayer
	// Bplayer情報の取得
	CBasePlayer* pBasePlayer = pGame->GetBasePlayer();	// Bplayer
	
	// メッシュフィールド情報
	CMeshField* pMeshField = pGame->GetMeshField();
	
	// 状態によって判定切り替え
	switch (m_state)
	{
	case STATE_DELIVER:	// 運搬中
		// 運搬時の更新処理
		UpdateDeliver();
		break;

	case STATE_FALLING:	// 落下中
		// 落下中の更新処理
		UpdateFalling(pLeftPlayer, pRightPlayer, pBasePlayer, pMeshField);
		break;

	case STATE_FIELD:	// フィールド上待機
		// フィールド上待機中の更新処理
		UpdateField(pLeftPlayer, pRightPlayer, pBasePlayer, pMeshField);
		break;

	case STATE_HOMING:	// 追尾
		// 追尾時の更新処理
		UpdateHoming(pLeftPlayer, pRightPlayer, pBasePlayer, pMeshField);
		break;
	}

	// 汎用的な当たり判定
	GenericUpdate();
}

//=============================
// アイテムの色を自動変更
//=============================
void CItem::ColorChanger(void)
{
	switch (m_colorChenger)
	{
	case ADDBLUE:	// B++
		m_col.b += CHANGECOLOR;		// Bを加算
		if (m_col.b >= 1.0f)
		{
			m_colorChenger = DISRED;
		}
		break;

	case DISRED:	// R--
		m_col.r -= CHANGECOLOR;	// Rを減算
		if (m_col.r <= 0.0f)
		{
			m_colorChenger = ADDGREEN;
		}
		break;

	case ADDGREEN:	// G++
		m_col.g += CHANGECOLOR;		// Gを加算
		if (m_col.g >= 1.0f)
		{
			m_colorChenger = DISBLUE;
		}
		break;

	case DISBLUE:	// B--
		m_col.b -= CHANGECOLOR;	// Bを減算
		if (m_col.b <= 0.0f)
		{
			m_colorChenger = ADDRED;
		}
		break;

	case ADDRED:	// R++
		m_col.r += CHANGECOLOR;		// Rを加算
		if (m_col.r >= 1.0f)
		{
			m_colorChenger = DISGREEN;
		}
		break;

	case DISGREEN:	// G--
		m_col.g -= CHANGECOLOR;	// Gを減算
		if (m_col.g <= 0.0f)
		{
			m_colorChenger = ADDBLUE;
		}
		break;
	}

	// 色変更を適応
	SetColor(CObjectX::COLORTYPE_CHANGE, m_col);
}