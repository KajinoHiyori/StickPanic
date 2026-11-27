//========================================================
// 
// Bplayer処理[baseplayer.cpp]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "baseplayer.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "triangle.h"
#include "camera.h"
#include "input.h"
#include "color.h"
#include "debugproc.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "model.h"
#include "motion.h"
#include "textreader.h"
#include "shadow.h"
#include "meshfield.h"
#include "obsculate.h"
#include "lifeUI.h"
#include "object3D.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "ranking.h"
#include "credit.h"
#include "effect.h"
#include "smoke.h"
#include "particle.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================
#define BASE_SPEED			(8.25f)	// ベースプレイヤーの移動速度
#define MOVE_RANGE			(TRIANGLE_RANGE * 0.5f * 0.75f)	// 追従距離
#define FLOATING			(120.0f)	// 浮遊距離
#define LR_DISTANCE			(400.0f)	// LRプレイヤー間の距離
#define STOP_LINE			(600.0f)	// 中点と一定距離になったら移動停止
#define FLOATING_FRAME		(60)		// 浮遊間隔
#define FLOATING_HEIGHT		(20.0f)		// 浮遊高度
#define ROT_SIZE			(50.0f)	// 回転制限
#define OVER_SMOKE			(5)	// 煙生成[ゲームオーバー時]
#define TUTORIAL_LINE		(1)	// チュートリアル中のみ死亡不可に設定
#define DEATH_VIBRATE_TIME	(360)	// 死亡時のバイブレーション継続時間
#define SHAKE_SPEED			(2.0f)	// 振動速度
#define SHAKE_INTERVAL		(6)		// 振動
#define FILENAME			("data\\SCRIPTS\\baseplayer.txt")	// ベースプレイヤー情報

//=============================
// コンストラクタ
//=============================
CBasePlayer::CBasePlayer(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_pos = INIT_D3DVEC3;		// モデルの位置
	m_posOld = INIT_D3DVEC3;	// モデルの1フレーム前の位置
	m_move = INIT_D3DVEC3;		// モデルの移動量
	m_rot = INIT_D3DVEC3;		// モデルの向き
	m_rotDest = INIT_D3DVEC3;	// モデルの目的の向き
	m_posCenter = INIT_D3DVEC3;	// LRplayerの中点
	memset(&m_apModel[0], NULL, sizeof m_apModel);	// モデルのポインタ
	m_nNumModel = 0;			// モデル総数
	m_pMotion = NULL;			// モーション情報
	m_pShadow = NULL;			// 影情報
	m_fSpeed = 0.0f;	// 移動速度
	m_fDistance = 0.0f;	// L/Rプレイヤー間の距離
	m_fRadius = 0.0f;	// プレイヤーの行動可能範囲
	m_fDistanceLeft = 0.0f;	// Lplayerとの距離
	m_fDistanceRight = 0.0f;	// Rplayerとの距離
	m_nLife = 0;		// 体力
	m_nCntFloating = 0;	// 浮遊間隔をカウント
	m_fFloating = 0.0f;		// 高度
	m_fFloatingDest = 0.0f;		// 高度目的値
	m_damageState = DAMAGESTATE_NONE;	// 状態管理
	m_nCntState = 0;			// ステート管理カウンター
	m_colorChenger = ADDBLUE;	// 色の自動変更
	m_col = COLOR_WHITE;		// 色
	m_nSmokeCounter = 0;	// 煙生成間隔をカウント
	m_nSmokeInterval = 0;	// 煙生成間隔を管理
	m_bSmokeGenerate = false;	// 煙生成情報
	m_colMove = SIGNAL_RED;		// 移動状態を管理
	m_bShake = true;			// 被弾時の振動を管理
}

//=============================
// デストラクタ
//=============================
CBasePlayer::~CBasePlayer()
{

}

//=============================
// Bplayer生成処理
//=============================
CBasePlayer* CBasePlayer::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	CBasePlayer* pBasePlayer = NULL;	// オブジェクトへのポインタを用意
	if (pBasePlayer == NULL)
	{ // NULLが設定できている場合
		pBasePlayer = new CBasePlayer;
		if (pBasePlayer != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pBasePlayer->Init(pos, rot);

			// 種類設定
			pBasePlayer->SetType(TYPE_BASEPLAYER);

			return pBasePlayer;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CBasePlayer::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	// 初期化
	m_pos = pos;
	m_posOld = pos;
	m_move = INIT_D3DVEC3;
	m_rot = rot;
	m_rotDest = rot;
	m_posCenter = INIT_D3DVEC3;
	m_fSpeed = BASE_SPEED;
	m_nLife = LIFE_BASE;
	m_fFloatingDest = FLOATING_HEIGHT;
	m_fDistanceLeft = 0.0f;
	m_fDistanceRight = 0.0f;
	m_nSmokeInterval = SMOKE_INTERVAL;

	// モデルの読み込み
	CTextReader* pText = new CTextReader;
	pText->Load(FILENAME);
	m_nNumModel = pText->GetNumModel();;

	// モデルの用意
	for (int nModel = 0; nModel < m_nNumModel; nModel++)
	{
		D3DXVECTOR3 pos = pText->GetPosition(nModel);	// 位置取得
		D3DXVECTOR3 rot = pText->GetRotation(nModel);	// 角度取得
		char* pFileName = pText->GetFileName(nModel);	// ファイル名取得
		m_apModel[nModel] = CModel::Create(pos, rot, pFileName);
	}

	// 親モデルの設定
	for (int nModel = 0; nModel < m_nNumModel; nModel++)
	{
		int nParent = pText->GetParent(nModel);	// 親インデックスの取得
		if (nParent == -1)
		{ // 親がいない
			m_apModel[nModel]->SetParent(NULL);
		}
		else
		{ // 親がいる
			m_apModel[nModel]->SetParent(m_apModel[nParent]);
		}
	}

	// モーションの生成
	if (m_pMotion == NULL)
	{ // モーションが設定されていない
		m_pMotion = new CMotion;
		if (m_pMotion == NULL)
		{ // インスタンス生成に失敗
			return E_FAIL;
		}
	}
	else
	{ // モーション情報の初期化に失敗
		return E_FAIL;
	}

	// モーションにモデルの情報を設定
	m_pMotion->SetModel(&m_apModel[0], m_nNumModel);

	// モーション情報の設定
	for (int nCntMotion = 0; nCntMotion < MOTIONTYPE_MAX; nCntMotion++)
	{
		CMotion::INFO Info;
		memset(&Info, 0, sizeof Info);
		Info = pText->GetInfo(nCntMotion);

		m_pMotion->SetInfo(Info);
	}

	// モーションの設定
	m_pMotion->Set(MOTIONTYPE_NUTORAL, false, 0);

	// テキストの破棄
	delete pText;
	pText = NULL;

	// 影の設定
	m_pShadow = CShadow::Create(CShadow::TYPE_CIRCLE, pos, rot, SHADOW_BASE, SHADOW_BASE);
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CBasePlayer::Uninit(void)
{
	// モデルの終了処理
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{
		if (m_apModel[nCntModel] != NULL)
		{ // 使用されていた場合
			m_apModel[nCntModel]->Uninit();
			delete m_apModel[nCntModel];
			m_apModel[nCntModel] = NULL;
		}
	}

	// モーションの破棄
	if (m_pMotion != NULL)
	{ // モーションが用意されていた場合
		delete m_pMotion;
		m_pMotion = NULL;
	}

	// 影の破棄
	m_pShadow = NULL;
}

//=============================
// 更新処理
//=============================
void CBasePlayer::Update(void)
{
	// デバッグ表示
	CDebugProc* pDebugProc = CManager::GetDebugProc();

	// シーン情報
	CScene::MODE mode = CManager::GetMode();

	// フィールド情報
	CMeshField* pMeshField = NULL;

	m_posOld = m_pos;	// 過去の位置を保存

	// シーンごとに処理を分割
	switch (mode)
	{
	case CScene::MODE_TITLE:	// タイトル
		// タイトル処理
		UpdateTitle();
		pMeshField = static_cast<CTitle*>(CManager::GetScene())->GetMeshField();
		break;

	case CScene::MODE_TUTORIAL:	// チュートリアル
		// チュートリアル処理
		UpdateTutorial();
		pMeshField = static_cast<CTutorial*>(CManager::GetScene())->GetMeshField();
		break;

	case CScene::MODE_GAME:		// ゲーム
		// ゲーム処理
		UpdateGame();
		pMeshField = static_cast<CGame*>(CManager::GetScene())->GetMeshField();
		break;

	case CScene::MODE_RESULT:	// リザルト
		// リザルト処理
		UpdateResult();
		pMeshField = static_cast<CResult*>(CManager::GetScene())->GetMeshField();
		break;

	case CScene::MODE_RANKING:	// ランキング
		// ランキング処理
		UpdateRanking();
		pMeshField = static_cast<CRanking*>(CManager::GetScene())->GetMeshField();
		break;

	case CScene::MODE_CREDIT:	// クレジット
		// クレジット処理
		UpdateCredit();
		pMeshField = static_cast<CCredit*>(CManager::GetScene())->GetMeshField();
		break;
	}
	
	// 影の更新
	if (pMeshField != NULL)
	{
		m_pShadow->SetPosition(m_pos, m_rot, pMeshField);
	}

	// 煙生成処理
	SmokeGenerator();

	// デバック表示=================================================================================
	pDebugProc->Print("BaseLife : %d\n", m_nLife);
	pDebugProc->Print("LPlayerとRPlayerの距離 : %.2f\n", m_fDistance);
	pDebugProc->Print("移動可能半径 : %.2f\n", m_fRadius);
	pDebugProc->Print("ベースプレイヤーの位置 : (%.2f, %.2f, %.2f)\n", m_pos.x, m_pos.y, m_pos.z);
	pDebugProc->Print("ベースプレイヤー移動量 : (%.2f, %.2f, %.2f)\n", m_move.x, m_move.y, m_move.z);
}

//=============================
// 描画処理
//=============================
void CBasePlayer::Draw(void)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス

	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&m_mtxWorld);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rot.y, m_rot.x, m_rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// モデルごとに描画
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{
		if (m_apModel[nCntModel] != NULL)
		{ // 使用されていた場合
			// モデルの描画
			m_apModel[nCntModel]->Draw();
		}
	}
}

//=============================
// 障害物との衝突判定
//=============================
bool CBasePlayer::CollisionObsculate(D3DXVECTOR3 pos, D3DXVECTOR3 posOld)
{
	bool bCollision = false;
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITY; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定

			// オブジェクトとの当たり判定
			if (pObject->GetType() == CObject::TYPE_OBSCURATE)
			{ // 障害物の場合
				CObsculate* pObsculate = static_cast<CObsculate*>(pObject);
				bCollision = pObsculate->CollisionOther(&pos, posOld, COLLISION_BASE * 0.5f, COLLISION_BASEHEIGHT);	// 当たり判定
				if (bCollision == true)
				{
					m_move *= -1.0f;
					SetPosition(pos);
				}
			}
			pObject = pObjectNext;	// NULL判定を行う
		}
	}
	return bCollision;
}

//=============================
// 体力減少処理
//=============================
void CBasePlayer::DisLife(int nAttack)
{
#ifdef ENABLE_DAMAGE
	if (m_damageState == DAMAGESTATE_NONE)
	{ // 通常状態の場合のみダメージを受ける
		CManager::GetSound()->Play(CSound::SE_WARNING);
		// 体力を減らす
		m_nLife -= nAttack;

		if (CManager::GetMode() == CScene::MODE_TUTORIAL && m_nLife <= TUTORIAL_LINE)
		{
			m_nLife = TUTORIAL_LINE;
		}

		// ステートを切り替える
		SetState(DAMAGESTATE_DAMAGE, DAMAGE_TIME);
		// ダメージを受けた際のUIを生成
		CLifeUI::Create(m_pos, COLOR_RED, CLifeUI::TYPE_DIS, nAttack);
	}
#endif // ENABLE_DAMAGE

	if (m_nLife <= 0)
	{ // 体力が尽きた場合
		CParticle::Create(m_pos, CParticle::TYPE_SMOKE, COLOR_YELLOW, B_PARTICLE_LIFE);
		CParticle::Create(m_pos, CParticle::TYPE_SMOKE, COLOR_CYAN, B_PARTICLE_LIFE);
		CParticle::Create(m_pos, CParticle::TYPE_SMOKE, COLOR_ORANGE, B_PARTICLE_LIFE);
		CManager::GetSound()->Play(CSound::SE_BOMB);
		Release();
		// シーン情報を取得
		CScene* pScene = CManager::GetScene();
		if (CManager::GetMode() == CScene::MODE_GAME)
		{
			CGame* pGame = static_cast<CGame*>(pScene);
			pGame->DestroyBasePlayer();

			// 三角形を破棄
			CTriangle* pTriangle = pGame->GetTriangle();
			pTriangle->Release();
			pGame->DestroyTriangle();
			// ゲームステートを敗北に設定
			pGame->SetState(CGame::STATE_LOSER);
		}
		else if (CManager::GetMode() == CScene::MODE_TUTORIAL)
		{
			CTutorial* pTutorial = static_cast<CTutorial*>(pScene);
			pTutorial->DestroyBasePlayer();

			// 三角形を破棄
			CTriangle* pTriangle = pTutorial->GetTriangle();
			pTriangle->Release();
			pTutorial->DestroyTriangle();
			// ゲームステートを敗北に設定
			pTutorial->SetState(CTutorial::STATE_LOSER);
		}
		// 影を破棄
		m_pShadow->Release();

		// 強振動を設定
		CInputJoypad* pJoypad = CManager::GetInputJoypad();
		int nLeft = pJoypad->GetVibrationLeft();
		int nRight = pJoypad->GetVibrationRight();
		nLeft += DEATH_VIBRATION;
		nRight += DEATH_VIBRATION;
		pJoypad->SetVibration(nLeft, nRight, DEATH_VIBRATE_TIME);
	}
}

//=============================
// 体力回復処理
//=============================
void CBasePlayer::Recover(int nRecover)
{
	// 体力を回復する
	m_nLife += nRecover;
	// 回復した際のUIを生成
	CLifeUI::Create(m_pos, COLOR_GREEN, CLifeUI::TYPE_ADD, nRecover);

	if (m_nLife >= LIFE_BASE)
	{ // 基準値を越えた場合補正
		m_nLife = LIFE_BASE;
	}
}

//=============================
// タイトル処理
//=============================
void CBasePlayer::UpdateTitle(void)
{
	// 浮遊演出
	Floating();

	// メッシュフィールドとの当たり判定
	CollisionMesh(static_cast<CTitle*>(CManager::GetScene())->GetMeshField());
}

//=============================
// チュートリアル処理
//=============================
void CBasePlayer::UpdateTutorial(void)
{
	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CTutorial* pTutorial = static_cast<CTutorial*>(pScene);

	if (pTutorial->GetState() == CGame::STATE_CLEAR || pTutorial->GetState() == CGame::STATE_LOSER)
	{ // 終了状態||ポーズ中で早期リターン
		return;
	}

	// ダメージステート管理
	DamageStateManager();

	// デバッグ表示
	CDebugProc* pDebugProc = CManager::GetDebugProc();

	// プレイヤー情報の取得
	CLeftPlayer* pLeftPlayer = pTutorial->GetLeftPlayer();		// Lプレイヤー
	CRightPlayer* pRightPlayer = pTutorial->GetRightPlayer();	// Rプレイヤー
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();		// Lプレイヤーの位置
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();		// Rプレイヤーの位置

	// メッシュフィールド情報を取得
	CMeshField* pMeshField = pTutorial->GetMeshField();

	// 各種計算処理
	Calculation(posLeft, posRight);

	// プレイヤーの方向を補正
	Direction();

	// 追従処理
	Following(pLeftPlayer, pRightPlayer);

	// 浮遊演出
	Floating();

	// メッシュフィールドとの当たり判定
	CollisionMesh(pMeshField);

	// 移動量の更新
	m_pos += m_move;

	// 移動量の更新
	m_move.x += (0.0f - m_move.x) * CORRECTION_MOVE;
	m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;
	m_move.z += (0.0f - m_move.z) * CORRECTION_MOVE;
}

//=============================
// ゲーム処理
//=============================
void CBasePlayer::UpdateGame(void)
{
	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CGame* pGame = static_cast<CGame*>(pScene);

	if (pGame->GetState() == CGame::STATE_CLEAR || pGame->GetState() == CGame::STATE_LOSER || pGame->GetEneblePause() == true)
	{ // 終了状態||ポーズ中で早期リターン
		return;
	}
	
	// ダメージステート管理
	DamageStateManager();

	// デバッグ表示
	CDebugProc* pDebugProc = CManager::GetDebugProc();

	// プレイヤー情報の取得
	CLeftPlayer* pLeftPlayer = pGame->GetLeftPlayer();		// Lプレイヤー
	CRightPlayer* pRightPlayer = pGame->GetRightPlayer();	// Rプレイヤー
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();		// Lプレイヤーの位置
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();		// Rプレイヤーの位置

	// メッシュフィールド情報を取得
	CMeshField* pMeshField = pGame->GetMeshField();

	// 各種計算処理
	Calculation(posLeft, posRight);
	
	// プレイヤーの方向を補正
	Direction();

	// 追従処理
	Following(pLeftPlayer, pRightPlayer);

	// 浮遊演出
	Floating();

	// メッシュフィールドとの当たり判定
	CollisionMesh(pMeshField);

	// 移動量の更新
	m_pos += m_move;

	// 移動量の更新
	m_move.x += (0.0f - m_move.x) * CORRECTION_MOVE;
	m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;
	m_move.z += (0.0f - m_move.z) * CORRECTION_MOVE;
}

//=============================
// リザルト処理
//=============================
void CBasePlayer::UpdateResult(void)
{
	if (static_cast<CResult*>(CManager::GetScene())->GetClear() == true)
	{ // クリア時の浮遊
		// 浮遊演出
		Floating();

		// メッシュフィールドとの当たり判定
		CollisionMesh(static_cast<CResult*>(CManager::GetScene())->GetMeshField());
	}
	else
	{
		m_nSmokeCounter++;	// 煙を出す
		if (m_nSmokeCounter >= OVER_SMOKE)
		{
			m_nSmokeCounter = 0;
			float moveX = sinf((float)((rand() % 628) - 314) / 100.0f);
			float moveY = (rand() % SMOKE_MOVEY + SMOKE_MOVEYNIM);
			float moveZ = cosf((rand() % 628 - 314) / 100.0f);
			CSmoke::Create(m_pos, D3DXVECTOR3(moveX, moveY, moveZ), COLOR_OVERHEAT);
		}
	}
}

//=============================
// ランキング処理
//=============================
void CBasePlayer::UpdateRanking(void)
{
	// 浮遊演出
	Floating();

	// メッシュフィールドとの当たり判定
	CollisionMesh(static_cast<CRanking*>(CManager::GetScene())->GetMeshField());
}

//=============================
// クレジット処理
//=============================
void CBasePlayer::UpdateCredit(void)
{
	// 浮遊演出
	Floating();

	// メッシュフィールドとの当たり判定
	CollisionMesh(static_cast<CCredit*>(CManager::GetScene())->GetMeshField());
}

//=============================
// プレイヤーの色を自動変更
//=============================
void CBasePlayer::ColorChanger(void)
{
	switch (m_colorChenger)
	{
	case ADDBLUE:	// B++
		m_col.b += STARCOLOR_CHANGE * m_nCntState;		// Bを加算
		if (m_col.b >= 1.0f)
		{
			m_colorChenger = DISRED;
		}
		break;

	case DISRED:	// R--
		m_col.r -= STARCOLOR_CHANGE * m_nCntState;	// Rを減算
		if (m_col.r <= 0.0f)
		{
			m_colorChenger = ADDGREEN;
		}
		break;

	case ADDGREEN:	// G++
		m_col.g += STARCOLOR_CHANGE * m_nCntState;		// Gを加算
		if (m_col.g >= 1.0f)
		{
			m_colorChenger = DISBLUE;
		}
		break;

	case DISBLUE:	// B--
		m_col.b -= STARCOLOR_CHANGE * m_nCntState;	// Bを減算
		if (m_col.b <= 0.0f)
		{
			m_colorChenger = ADDRED;
		}
		break;

	case ADDRED:	// R++
		m_col.r += STARCOLOR_CHANGE * m_nCntState;		// Rを加算
		if (m_col.r >= 1.0f)
		{
			m_colorChenger = DISGREEN;
		}
		break;

	case DISGREEN:	// G--
		m_col.g -= STARCOLOR_CHANGE * m_nCntState;	// Gを減算
		if (m_col.g <= 0.0f)
		{
			m_colorChenger = ADDBLUE;
		}
		break;
	}
}

//=============================
// ダメージステート管理処理
//=============================
void CBasePlayer::DamageStateManager(void)
{
	// ステート管理カウンター
	if (m_damageState != DAMAGESTATE_NONE)
	{ // 特殊状態
		m_nCntState--;	// カウンターの減算
		if (m_nCntState < 0)
		{ // 一定時間経過後に通常に戻す
			if (m_damageState == DAMAGESTATE_STAR)
			{
				CManager::GetSound()->Stop(CSound::SE_INVINCIBLE_B);
			}
			m_nCntState = 0;
			m_damageState = DAMAGESTATE_NONE;
		}
	}
	float fRate = 1.0f - ((float)m_nCntState / (float)DAMAGE_TIME);
	D3DXVECTOR3 rotCamera = CManager::GetCamera()->GetRotation();

	// ステートに応じてモデルの色を変更
	switch (m_damageState)
	{
	case DAMAGESTATE_NONE:	// 通常状態
		for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
		{ // 色を通常に設定
			m_apModel[nCntModel]->SetColor(CModel::COLORTYPE_DEFAULT);
		}
		break;

	case DAMAGESTATE_DAMAGE:	// ダメージ状態
		for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
		{ // 色を赤に変更
			m_apModel[nCntModel]->SetColor(CModel::COLORTYPE_CHANGE, COLOR_RED);
		}
		// ダメージを受けている状態は左右に揺らす
		if (m_bShake == true)
		{
			m_move.x += cosf(rotCamera.y) * SHAKE_SPEED * fRate;
			m_move.z -= sinf(rotCamera.y) * SHAKE_SPEED * fRate;
		}
		else
		{
			m_move.x -= cosf(rotCamera.y) * SHAKE_SPEED * fRate;
			m_move.z += sinf(rotCamera.y) * SHAKE_SPEED * fRate;
		}

		if (m_nCntState % SHAKE_INTERVAL == 0)
		{ // 規定フレームに到達次第移動方向を切り替え
			m_bShake = m_bShake ^ 1;
		}
		break;

	case DAMAGESTATE_STAR:	// 無敵状態
		ColorChanger();	// 色の自動変更処理
		for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
		{ // 色を赤に変更
			m_apModel[nCntModel]->SetColor(CModel::COLORTYPE_CHANGE, m_col);
		}
		break;
	}
}

//=============================
// 各種計算処理
//=============================
void CBasePlayer::Calculation(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight)
{
	// L/Rプレイヤー間の距離を求める
	m_fDistance = ((posLeft.x - posRight.x) * (posLeft.x - posRight.x)) + ((posLeft.z - posRight.z) * (posLeft.z - posRight.z));
	m_fDistance = sqrtf(m_fDistance);

	// 行動範囲を設定
	m_fRadius = (TRIANGLE_RANGE - m_fDistance) * 0.5f;	// (全体の長さ-プレイヤー間の距離) * 0.5f

	// 2点との角度を求める[余弦定理の利用]
	float fAngle = (m_fRadius * m_fRadius + m_fRadius * m_fRadius - m_fDistance * m_fDistance) / (2 * m_fRadius * m_fRadius);
	fAngle = AngleNormalize(fAngle);

	// 各プレイヤーとの距離
	m_fDistanceLeft = ((posLeft.x - m_pos.x) * (posLeft.x - m_pos.x)) + ((posLeft.z - m_pos.z) * (posLeft.z - m_pos.z));
	m_fDistanceLeft = sqrtf(m_fDistanceLeft);
	m_fDistanceRight = ((posRight.x - m_pos.x) * (posRight.x - m_pos.x)) + ((posRight.z - m_pos.z) * (posRight.z - m_pos.z));
	m_fDistanceRight = sqrtf(m_fDistanceRight);

	// LRプレイヤーの中点を計算
	m_posCenter = (posLeft + posRight) * 0.5f;
}

//=============================
// 向き補正処理
//=============================
void CBasePlayer::Direction(void)
{
	float fRotSize = ((m_posCenter.x - m_pos.x) * (m_posCenter.x - m_pos.x)) + ((m_posCenter.z - m_pos.z) * (m_posCenter.z - m_pos.z));
	fRotSize = sqrtf(fRotSize);
	if (ROT_SIZE <= fRotSize)
	{ // 規定範囲内
		D3DXVECTOR3 VecToCenter = m_posCenter - m_pos;
		D3DXVec3Normalize(&VecToCenter, &VecToCenter);	// 正規化
		m_rotDest.y = atan2f(-VecToCenter.x, -VecToCenter.z);
	}
	float fRotDiffKey = AngleNormalize(m_rotDest.y - m_rot.y);	// 差分を計算
	m_rot.y += (fRotDiffKey)*CORRECTION_ROT;
	m_rot.y = AngleNormalize(m_rot.y);
}

//=============================
// 追従処理
//=============================
void CBasePlayer::Following(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer)
{
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	float fLeft = sqrtf(((posLeft.x - m_pos.x) * (posLeft.x - m_pos.x)) + ((posLeft.z - m_pos.z) * (posLeft.z - m_pos.z)));
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();
	float fRight = sqrtf(((posRight.x - m_pos.x) * (posRight.x - m_pos.x)) + ((posRight.z - m_pos.z) * (posRight.z - m_pos.z)));
	CManager::GetDebugProc()->Print("fLeft = %f, fRight = %f", fLeft, fRight);

	if (m_fDistance < LR_DISTANCE)
	{ // 設定半径より近い && LR間の距離が一定以下
		// 中点との距離を計算
		float fLength = ((m_posCenter.x - m_pos.x) * (m_posCenter.x - m_pos.x)) + ((m_posCenter.z - m_pos.z) * (m_posCenter.z - m_pos.z));
		fLength = sqrtf(fLength);

		// 移動ベクトルを求める
		D3DXVECTOR3 vecMove = INIT_D3DVEC3;
		vecMove.x = (m_posCenter.x - m_pos.x);
		vecMove.z = (m_posCenter.z - m_pos.z);

		if (fLength < STOP_LINE || fLeft < CROSSBASE_LENGTH || fRight < CROSSBASE_LENGTH)
		{ // 中点との距離がSTOP_LINEより近づいたら移動停止
			m_colMove = SIGNAL_YELLOW;
		}
		else if (pLeftPlayer->GetKnockBack() == true || pRightPlayer->GetKnockBack() == true)
		{ // ノックバック中は停止
			m_move = INIT_D3DVEC3;
			m_colMove = SIGNAL_RED;
		}
		else
		{ // 移動方向を設定
			float fMove = atan2f(vecMove.x, vecMove.z);
			m_move.x = sinf(fMove) * m_fSpeed;
			m_move.z = cosf(fMove) * m_fSpeed;
			m_colMove = SIGNAL_GREEN;
		}
	}
	else
	{ // 追従状態でない場合移動停止
		m_move = INIT_D3DVEC3;
		m_colMove = SIGNAL_RED;
	}
}

//=============================
// メッシュとの判定処理
//=============================
void CBasePlayer::CollisionMesh(CMeshField* pMeshField)
{
	float fHeight = pMeshField->GetHeight(m_pos);
	m_pos.y = fHeight + FLOATING;
	m_pos.y += m_fFloating;	// 浮遊の分を加算
}

//=============================
// 浮遊処理
//=============================
void CBasePlayer::Floating(void)
{
	m_nCntFloating++;
	float fRate = static_cast<float>(m_nCntFloating) / static_cast<float>(FLOATING_FRAME);
	float fDiff = m_fFloatingDest - m_fFloating;
	m_fFloating = m_fFloating + fDiff * fRate;
	if (m_nCntFloating >= FLOATING_FRAME)
	{ // 上昇下降切り替え
		m_nCntFloating = 0;
		m_fFloatingDest *= -1.0f;
	}
}

//=============================
// 煙生成処理
//=============================
void CBasePlayer::SmokeGenerator(void)
{
	if (m_nLife <= SMOKE_START)
	{ // 規定体力以下で煙を生成
		m_nSmokeInterval = m_nLife;
		m_nSmokeCounter++;
		if (m_nSmokeCounter >= m_nSmokeInterval)
		{ // 一定時間経過で煙を自動生成
			m_nSmokeCounter = 0;
			float moveX = sinf((float)((rand() % 628) - 314) / 100.0f);
			float moveY = (rand() % SMOKE_MOVEY + SMOKE_MOVEYNIM);
			float moveZ = cosf((rand() % 628 - 314) / 100.0f);
			CSmoke::Create(m_pos, D3DXVECTOR3(moveX, moveY, moveZ), COLOR_OVERHEAT);
			m_bSmokeGenerate = true;
		}
		else
		{
			m_bSmokeGenerate = false;
		}
	}
}
