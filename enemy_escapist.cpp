//========================================================
// 
// 逃亡敵処理[enemy_escapist.cpp]
// 一定距離近づくと逃げる
// 一定時間経過で消滅するが、倒すと高スコア獲得
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "enemy_escapist.h"
#include "camera.h"
#include "input.h"
#include "color.h"
#include "debugproc.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "meshfield.h"
#include "baseplayer.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "obsculate.h"
#include "particle.h"

//=============================
// マクロ定義
//=============================
#define SPEED_CHANGER	(0.05f)	// 移動速度管理
#define INERTIA			(0.3f)	// 回転慣性
#define SPEED			(5.5f)	// 移動速度
#define HOMING_SPEED	(1.5f)	// ホーミング速度
#define HOMING_RADIUS	(200.0f)	// 規定範囲内にプレイヤーが来たらホーミング
#define GET				(50.0f)		// 規定範囲内にプレイヤーが来たら獲得
#define FRAME			(390.0f)		// フレーム処理
#define ATTACK_LINE		(100.0f)	// 攻撃開始範囲
#define ESCAPIST_SIZE	(30.0f)			// 当たり判定サイズ
#define RUNNNING_HEIGHT	(100.0f)		// 当たり判定[高さ]
#define ATTACK			(2)		// 攻撃力
#define SHADOW_SIZE		(30.0f)	// 影の大きさ
#define LIFE			(120)	// 体力
#define ESCAPE_SIZE		(300.0f)	// 逃亡開始範囲
#define EXTINCTION		(360)	// 消滅までの時間
#define MIN_SPEED		(1.5f)	// リザルト速度
#define PARTICLE_LIFE	(30)	// パーティクル継続時間

//=============================
// コンストラクタ
//=============================
CEscapist::CEscapist(CObject::PRIORITY priority) : CEnemy(priority)
{
	// 値のクリア
	m_posDest = INIT_D3DVEC3;	// 目的地
	m_posOld = INIT_D3DVEC3;	// モデルの1フレーム前の位置
	m_move = INIT_D3DVEC3;		// モデルの移動量
	m_rotDest = INIT_D3DVEC3;	// モデルの目的の向き
	m_fSpeed = 0.0f;	// 移動速度
	m_fSpeedCounter = 0;	// 移動速度管理
	m_bKnockback = false;	// ノックバック管理
	m_nExtinction = 0;		// 消滅までのカウンター
	m_pCylinder = NULL;		// シリンダー情報
}

//=============================
// デストラクタ
//=============================
CEscapist::~CEscapist()
{

}

//=============================
// 逃亡敵生成処理
//=============================
CEscapist* CEscapist::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type)
{
	CEscapist* pEscapist = NULL;	// オブジェクトへのポインタを用意
	if (pEscapist == NULL)
	{ // NULLが設定できている場合
		pEscapist = new CEscapist;
		if (pEscapist != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pEscapist->Init(pos, rot, type);

			return pEscapist;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CEscapist::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type)
{
	// モデルを用意
	CEnemy::Init(pos, rot, type);	// 敵の初期化処理
	D3DXVECTOR3 move = INIT_D3DVEC3;	// 移動量の初期化
	m_fSpeed = SPEED;			// 速度
	m_fSpeedCounter = 0.0f;		// 速度管理
	m_nExtinction = EXTINCTION;	// 消滅までの時間

	// 影の生成
	SetShadow(pos, rot, SHADOW_SIZE, SHADOW_SIZE);

	// 寿命の設定
	SetLife(LIFE);

	// モーションの設定
	SetMotion(CEnemy::MOTIONTYPE_NUTORAL, false, ENEMY_BRENDFRAME);

	// 円柱の用意
	m_pCylinder = CMeshCylinder::Create(pos, INIT_D3DVEC3, COLOR_RED, CYLINDER_RADIUS, CYLINDER_HEIGHT);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CEscapist::Uninit(void)
{
	if (m_pCylinder != NULL)
	{ // シリンダー破棄
		m_pCylinder->Release();
		m_pCylinder = NULL;
	}

	// オブジェクト破棄
	CEnemy::Uninit();
}

//=============================
// 更新処理
//=============================
void CEscapist::Update(void)
{
	// シーン情報取得
	CScene::MODE mode = CManager::GetMode();

	// 現在地の取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();
	// 過去の位置を保存
	m_posOld = pos;

	// シーンによって処理を変更
	switch (mode)
	{
	case CScene::MODE_TITLE:	// タイトル

		break;

	case CScene::MODE_TUTORIAL:	// チュートリアル
		// チュートリアル処理
		UpdateTutorial();
		break;

	case CScene::MODE_GAME:	// ゲーム
		// ゲーム処理
		UpdateGame();
		break;

	case CScene::MODE_RESULT:	// リザルト
		// リザルト処理
		UpdateResult();
		break;
	}

	// 敵更新処理
	CEnemy::Update();
}

//=============================
// 描画処理
//=============================
void CEscapist::Draw(void)
{
	// 逃亡敵の描画
	CEnemy::Draw();
}

//=============================
// プレイヤーとの当たり判定
//=============================
bool CEscapist::CollisionPlayers(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer)
{
	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CGame* pGame = static_cast<CGame*>(pScene);

	if (pGame->GetState() != CGame::STATE_GAMING)
	{ // 終了状態で早期リターン
		return false;
	}

	bool bAttack = false;	// 攻撃の有無

	// 自身の座標取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();

	// プレイヤーの情報取得
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();	// 基点位置
	float fDistanceBase = ((pos.x - posBase.x) * (pos.x - posBase.x)) + ((pos.z - posBase.z) * (pos.z - posBase.z));
	fDistanceBase = sqrtf(fDistanceBase);	// Bplayerとの距離
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();	// Lplayerの位置
	float fDistanceLeft = ((pos.x - posLeft.x) * (pos.x - posLeft.x)) + ((pos.z - posLeft.z) * (pos.z - posLeft.z));
	fDistanceLeft = sqrtf(fDistanceLeft);	// Lplayerとの距離
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();	// Rplayerの位置
	float fDistanceRight = ((pos.x - posRight.x) * (pos.x - posRight.x)) + ((pos.z - posRight.z) * (pos.z - posRight.z));
	fDistanceRight = sqrtf(fDistanceRight);	// Rplayerとの距離

	if (m_bKnockback == false)
	{
		if (fDistanceBase < ATTACK_LINE)
		{ // 攻撃ラインに到達
			if (m_bKnockback == false)
			{
				m_move.x *= ATTACK_KNOCKBACK;
				if (GetJump() == false)
				{
					m_move.y = JUMP;
					SetJump(true);
				}
				m_move.z *= ATTACK_KNOCKBACK;
			}
			pBasePlayer->DisLife(ATTACK);
			m_bKnockback = true;
			bAttack = true;
		}
		else if (fDistanceLeft < ATTACK_LINE)
		{ // 攻撃ラインに到達
			if (m_bKnockback == false)
			{
				m_move.x *= ATTACK_KNOCKBACK;
				if (GetJump() == false)
				{
					m_move.y = JUMP;
					SetJump(true);
				}
				m_move.z *= ATTACK_KNOCKBACK;
			}
			pLeftPlayer->DisLife(ATTACK);
			m_bKnockback = true;
			bAttack = true;
		}
		else if (fDistanceRight < ATTACK_LINE)
		{ // 攻撃ラインに到達
			if (m_bKnockback == true)
			{
				m_move.x *= ATTACK_KNOCKBACK;
				if (GetJump() == false)
				{
					m_move.y = JUMP;
					SetJump(true);
				}
				m_move.z *= ATTACK_KNOCKBACK;
			}
			pRightPlayer->DisLife(ATTACK);
			m_bKnockback = true;
			bAttack = true;
		}
	}
	return bAttack;
}

//=============================
// 障害物との衝突判定
//=============================
bool CEscapist::CollisionObsculate(D3DXVECTOR3* pPos, D3DXVECTOR3 posOld, D3DXVECTOR3* pMove)
{
	bool bCollision = false;
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITY; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;
			// オブジェクトとの当たり判定
			if (pObject->GetType() == CObject::TYPE_OBSCURATE)
			{ // 障害物の場合
				CObsculate* pObsculate = static_cast<CObsculate*>(pObject);
				bOneCollision = pObsculate->CollisionOther(pPos, posOld, ESCAPIST_SIZE, RUNNNING_HEIGHT);	// 当たり判定
				if (bOneCollision == true)
				{
					// 衝突し続けるのを防ぐ
					if (pMove->x < 0.0f)
					{
						pMove->x += -1.0f;
					}
					else
					{
						pMove->x += 1.0f;
					}
					if (pMove->z < 0.0f)
					{
						pMove->z += -1.0f;
					}
					else
					{
						pMove->z += 1.0f;
					}
					bCollision = true;
				}
			}
			pObject = pObjectNext;	// NULL判定を行う
		}
	}
	return bCollision;
}

//=============================
// 向きを設定
//=============================
D3DXVECTOR3 CEscapist::SetRotation(CBasePlayer* pBasePlayer)
{
	// 現在の情報を取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();
	D3DXVECTOR3 rot = CEnemy::GetRotation();

	// 目的地の設定
	m_posDest = pBasePlayer->GetPosition();

	D3DXVECTOR3 vecMove = m_posDest - pos;	// 移動ベクトル
	vecMove *= -1.0f;	// 逃亡方向に設定
	D3DXVec3Normalize(&vecMove, &vecMove);	// 正規化

	// 向きの更新
	m_rotDest.y = atan2f(-vecMove.x, -vecMove.z);
	// Rplayerの方向を補正
	float fRotDiffKey = AngleNormalize(m_rotDest.y - rot.y);	// 差分を計算
	rot.y += (fRotDiffKey)*CORRECTION_ROT;
	rot.y = AngleNormalize(rot.y);
	CEnemy::SetRotation(rot);

	return vecMove;
}

//=============================
// メッシュフィールドとの判定
//=============================
void CEscapist::CollisionMesh(CMeshField* pMeshField)
{
	// 現在の情報を取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();

	float fHeight = pMeshField->GetHeight(pos);
	if (GetJump() == false || fHeight >= pos.y)
	{
		pos.y = fHeight;
		SetJump(false);
	}

	// 現在地を更新
	SetPosition(pos);
}

//=============================
// 出現時の更新処理
//=============================
void CEscapist::UpdateAppear(void)
{
	m_move.y -= GRAVITY * 2.0f;
	if (GetJump() == false)
	{
		// 接地&&追尾設定
		SetState(STATE_WAITING);

		// シリンダーの破棄
		m_pCylinder->Release();
		m_pCylinder = NULL;
	}
}

//=============================
// 待機時の更新処理
//=============================
void CEscapist::UpdateWaiting(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer)
{
	// 自身の情報を取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();

	// 各プレイヤー情報
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	float fDistanceBase = sqrtf(((pos.x - posBase.x) * (pos.x - posBase.x)) + ((pos.z - posBase.z) * (pos.z - posBase.z)));
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	float fDistanceLeft = sqrtf(((pos.x - posLeft.x) * (pos.x - posLeft.x)) + ((pos.z - posLeft.z) * (pos.z - posLeft.z)));
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();
	float fDistanceRight = sqrtf(((pos.x - posRight.x) * (pos.x - posRight.x)) + ((pos.z - posRight.z) * (pos.z - posRight.z)));

	if (fDistanceBase < ESCAPE_SIZE || fDistanceLeft < ESCAPE_SIZE || fDistanceRight < ESCAPE_SIZE)
	{ // 近づいた場合逃亡
		// 逃亡設定
		SetState(STATE_ESCAPE);
		SetMotion(MOTIONTYPE_MOVE, true, ENEMY_BRENDFRAME);
	}
}

//=============================
// 逃亡時の更新処理
//=============================
void CEscapist::UpdateEscape(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, D3DXVECTOR3 vecMove)
{
	if (m_bKnockback == true)
	{
		if (m_move.x >= -CANMOVE && m_move.x <= CANMOVE		// 移動量X判定
			&& m_move.z >= -CANMOVE && m_move.z <= CANMOVE)	// 移動量Z判定
		{ // 一定時間経過
			m_bKnockback = false;
		}
	}
	else if (m_bKnockback == false)
	{ // ノックバックでなければ移動方向を設定
		m_move = vecMove;
		m_move.x *= m_fSpeed;
		m_move.z *= m_fSpeed;
	}

	m_nExtinction--;	// 逃亡時間を減少
	if (m_nExtinction < 0)
	{ // 消滅

		// パーティクルを設置[自身の色に応じて変更]
		switch (CEnemy::GetColorType())
		{
		case CEnemy::COLORTYPE_GREEN:	// 緑
			CParticle::Create(CEnemy::GetPosition(), CParticle::TYPE_EXPLOSION, COLOR_GREENENEMY, PARTICLE_LIFE);
			break;

		case CEnemy::COLORTYPE_VIOLET:	// 紫
			CParticle::Create(CEnemy::GetPosition(), CParticle::TYPE_EXPLOSION, COLOR_VIOLETENEMY, PARTICLE_LIFE);
			break;
		}
		// 自身を破棄
		Release();
	}
}

//=============================
// 汎用的な更新処理
//=============================
void CEscapist::GenericUpdate(void)
{
	D3DXVECTOR3 pos = CEnemy::GetPosition();

	// 重力
	m_move.y -= GRAVITY * 2.0f;
	pos += m_move;

	// 移動量の更新
	m_move.x += (0.0f - m_move.x) * CORRECTION_MOVE;
	m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;
	m_move.z += (0.0f - m_move.z) * CORRECTION_MOVE;

	// 位置更新
	CEnemy::SetPosition(pos);
}

//=============================
// チュートリアル処理
//=============================
void CEscapist::UpdateTutorial(void)
{
	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CTutorial* pTutorial = static_cast<CTutorial*>(pScene);

	if (pTutorial->GetState() == CGame::STATE_CLEAR || pTutorial->GetState() == CGame::STATE_LOSER)
	{ // 終了状態で早期リターン
		return;
	}

	// 各プレイヤー情報
	CBasePlayer* pBasePlayer = pTutorial->GetBasePlayer();	// Bplayer
	CLeftPlayer* pLeftPlayer = pTutorial->GetLeftPlayer();	// Lplayer
	CRightPlayer* pRightPlayer = pTutorial->GetRightPlayer();	// Rplayer

	// メッシュフィールド情報
	CMeshField* pMeshField = pTutorial->GetMeshField();

	// 向き/移動方向の設定
	D3DXVECTOR3 vecMove = SetRotation(pBasePlayer);

	// ステートに応じて処理を変更
	switch (GetState())
	{
	case STATE_APPEAR:	// 出現中
		// 出現中の更新処理
		UpdateAppear();
		break;

	case STATE_WAITING:	// 待機中
		// 待機中の更新処理
		UpdateWaiting(pLeftPlayer, pRightPlayer, pBasePlayer);
		break;

	case STATE_ESCAPE:	// 逃亡中
		// 逃亡中の更新処理
		UpdateEscape(pLeftPlayer, pRightPlayer, pBasePlayer, vecMove);
		break;
	}

	// 現在地の取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();
	// 障害物との当たり判定
	bool bCollision = CollisionObsculate(&pos, m_posOld, &m_move);
	if (bCollision == true)
	{
		m_move.x *= -1.0f;
		m_move.z *= -1.0f;
		m_bKnockback = true;
	}

	// 汎用的な更新処理
	GenericUpdate();

	// オブジェクト3Dとの当たり判定
	CollisionMesh(pMeshField);

	// プレイヤーとの当たり判定
	CollisionPlayers(pLeftPlayer, pRightPlayer, pBasePlayer);
}

//=============================
// ゲーム処理
//=============================
void CEscapist::UpdateGame(void)
{
	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CGame* pGame = static_cast<CGame*>(pScene);

	if (pGame->GetState() == CGame::STATE_CLEAR || pGame->GetState() == CGame::STATE_LOSER || pGame->GetEneblePause() == true)
	{ // 終了状態で早期リターン
		return;
	}

	// 各プレイヤー情報
	CBasePlayer* pBasePlayer = pGame->GetBasePlayer();	// Bplayer
	CLeftPlayer* pLeftPlayer = pGame->GetLeftPlayer();	// Lplayer
	CRightPlayer* pRightPlayer = pGame->GetRightPlayer();	// Rplayer

	// メッシュフィールド情報
	CMeshField* pMeshField = pGame->GetMeshField();

	// 向き/移動方向の設定
	D3DXVECTOR3 vecMove = SetRotation(pBasePlayer);

	// ステートに応じて処理を変更
	switch (GetState())
	{
	case STATE_APPEAR:	// 出現中
		// 出現中の更新処理
		UpdateAppear();
		break;

	case STATE_WAITING:	// 待機中
		// 待機中の更新処理
		UpdateWaiting(pLeftPlayer, pRightPlayer, pBasePlayer);
		break;

	case STATE_ESCAPE:	// 逃亡中
		// 逃亡中の更新処理
		UpdateEscape(pLeftPlayer, pRightPlayer, pBasePlayer, vecMove);
		break;
	}

	// 現在地の取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();
	// 障害物との当たり判定
	bool bCollision = CollisionObsculate(&pos, m_posOld, &m_move);
	if (bCollision == true)
	{
		m_move.x *= -1.0f;
		m_move.z *= -1.0f;
		m_bKnockback = true;
	}

	// 汎用的な更新処理
	GenericUpdate();

	// オブジェクト3Dとの当たり判定
	CollisionMesh(pMeshField);

	// プレイヤーとの当たり判定
	CollisionPlayers(pLeftPlayer, pRightPlayer, pBasePlayer);
}

//=============================
// リザルト処理
//=============================
void CEscapist::UpdateResult(void)
{
	// 向きを反映
	D3DXVECTOR3 vecMove = SetRotation(static_cast<CResult*>(CManager::GetScene())->GetBasePlayer());

	// 速度変更
	m_fSpeedCounter += SPEED_CHANGER;
	m_fSpeedCounter = AngleNormalize(m_fSpeedCounter);
	m_fSpeed = sinf(m_fSpeedCounter) * MIN_SPEED;	// sin曲線で速度を変化させる
	if (m_fSpeed <= 0.0f)	// 0.0fを下回ったら正に戻す
	{
		m_fSpeed *= -1.0f;
	}

	// 追尾
	m_move = vecMove;
	m_move.x *= m_fSpeed;
	m_move.z *= m_fSpeed;

	// 汎用的な更新処理
	GenericUpdate();

	// メッシュフィールドと判定
	CollisionMesh(static_cast<CResult*>(CManager::GetScene())->GetMeshField());
}