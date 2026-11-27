//========================================================
// 
// Rplayer処理[rightplayer.cpp]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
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
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "ranking.h"
#include "credit.h"
#include "tutorialUI.h"
#include "particle.h"
#include "smoke.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================
#define FILE_NAME	("data\\SCRIPTS\\Rplayer.txt")	// ファイル名
#define PRESSANIM_NAME	("data\\TEXTURE\\pressAnim_R.png")	// 有効攻撃表示テクスチャ名
#define ANGLE_MAX		(-0.73f)	// 角度管理最大値
//#define ANGLE_MAX		(1.2f)	// 角度管理最大値

//=============================
// コンストラクタ
//=============================
CRightPlayer::CRightPlayer(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_pos = INIT_D3DVEC3;		// モデルの位置
	m_posOld = INIT_D3DVEC3;	// モデルの1フレーム前の位置
	m_move = INIT_D3DVEC3;		// モデルの移動量
	m_rot = INIT_D3DVEC3;		// モデルの向き
	m_rotDest = INIT_D3DVEC3;	// モデルの目的の向き
	memset(&m_apModel[0], NULL, sizeof m_apModel);	// モデルのポインタ
	m_nNumModel = 0;			// モデル総数
	m_pMotion = NULL;			// モーション情報
	m_pShadow = NULL;			// 影情報
	m_fSpeed = 0.0f;			// 移動速度
	m_fDistance = 0.0f;	// 現在の距離
	m_fDistanceOld = 0.0f;	// 過去の距離
	m_bJump = false;		// ジャンプ状態
	m_attackType = ATTACKTYPE_NONE;		// 攻撃種類
	m_attackState = ATTACKSTATE_NONE;	// 状態管理
	m_damageState = DAMAGESTATE_NONE;	// 状態管理
	m_nCntState = 0;			// ステート管理カウンター
	m_bKnockback = false;		// ノックバック状態を管理[true : ノックバック中 / false : ノックバックでない]
	m_nKnockbackCounter = 0;	// ノックバック管理
	m_fLife = 0;	// 体力
	m_colorChenger = ADDBLUE;	// 色の自動変更
	m_col = COLOR_WHITE;		// 色
	m_nAttackCounter = 0;		// 攻撃継続時間
	m_nIdx = 1;	// インデックス
#ifdef ENEBLE_SWITCHING
	m_bSwiching = true;	// 攻撃方法切り替え管理[true : 切り替え可能 / false : 切り替え不可能]
	m_nSwitchCounter = 0;	// 切り替え間隔を設定
#endif // ENEBLE_SWITCHING
	m_nSmokeCounter = 0;	// 煙生成間隔をカウント
	m_nSmokeInterval = 0;	// 煙生成間隔を管理
	m_bSmokeGenerate = false;
	m_pPressAnim = NULL;	// 有効攻撃表示
}

//=============================
// デストラクタ
//=============================
CRightPlayer::~CRightPlayer()
{

}

//=============================
// Rplayer生成処理
//=============================
CRightPlayer* CRightPlayer::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	CRightPlayer* pRightPlayer = NULL;	// オブジェクトへのポインタを用意
	if (pRightPlayer == NULL)
	{ // NULLが設定できている場合
		pRightPlayer = new CRightPlayer;
		if (pRightPlayer != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pRightPlayer->Init(pos, rot);

			// 種類設定
			pRightPlayer->SetType(TYPE_RIGHTPLAYER);

			return pRightPlayer;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CRightPlayer::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	// 初期化
	m_pos = pos;
	m_posOld = pos;
	m_move = INIT_D3DVEC3;
	m_rot = rot;
	m_rotDest = rot;
	m_fSpeed = SPEED;
	m_fLife = LIFE_LR;
	m_nAttackCounter = 0;
	m_nSmokeInterval = LR_SMOKE_INTERVAL;

	// モデルの読み込み
	CTextReader* pText = new CTextReader;
	pText->Load(FILE_NAME);
	m_nNumModel = pText->GetNumModel();	// モデル数の設定

	// モデルの用意
	for (int nModel = 0; nModel < m_nNumModel; nModel++)
	{
		D3DXVECTOR3 pos = pText->GetPosition(nModel);	// 位置取得
		D3DXVECTOR3 rot = pText->GetRotation(nModel);	// 角度取得
		char* pFileName = pText->GetFileName(nModel);	// ファイル名取得
		m_apModel[nModel] = CModel::Create(pos, rot, pFileName);	// モデルを用意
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
	m_pShadow = CShadow::Create(CShadow::TYPE_CIRCLE, pos, rot, SHADOW_WIDTH, SHADOW_DEPTH);

	m_attackState = ATTACKSTATE_NONE;	// 状態管理
	m_damageState = DAMAGESTATE_NONE;	// 状態管理
	m_attackType = ATTACKTYPE_GREEN;	// 攻撃種類

	// 有効攻撃表示生成
	m_pPressAnim = CBillboardAnim::Create(D3DXVECTOR3(m_pos.x, m_pos.y + PRESSANIM_POSY, m_pos.z), PRESSANIM_SIZE, PRESSANIM_SIZE, false);
	m_pPressAnim->SetAnimInfo(PRESSANIM_SIZE, PRESSANIM_SIZE, PRESSANIM_FRAME, PRESSANIM_MAXANIM, PRESSANIM_TEX_WIDTH, PRESSANIM_TEX_HEIGHT, true);
	m_pPressAnim->SetColor(COLOR_ORANGE);
	m_pPressAnim->SetTextureIdx(CManager::GetTexture()->Register(PRESSANIM_NAME));

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CRightPlayer::Uninit(void)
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

	// 有効攻撃表示破棄
	m_pPressAnim = NULL;
}

//=============================
// 更新処理
//=============================
void CRightPlayer::Update(void)
{
	// シーン情報
	CScene::MODE mode = CManager::GetMode();

	// メッシュフィールド情報
	CMeshField* pMeshField = NULL;

	// 過去の位置を保存
	m_posOld = m_pos;

	// 過去の距離を保存
	m_fDistanceOld = m_fDistance;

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
		pMeshField = static_cast<CResult*>(CManager::GetScene())->GetMeshField();
		// リザルト処理
		UpdateResult();
		break;

	case CScene::MODE_RANKING:	// ランキング
		break;

	case CScene::MODE_CREDIT:	// クレジット
		pMeshField = static_cast<CCredit*>(CManager::GetScene())->GetMeshField();
		break;
	}

	// モーションの更新
	m_pMotion->Update();

	if (pMeshField != NULL)
	{ // 影の更新
		m_pShadow->SetPosition(m_pos, m_rot, pMeshField);
	}

	// 煙生成処理
	SmokeGenerator();

	// 有効攻撃表示の更新
	D3DXVECTOR3 posAnim = INIT_D3DVEC3;
	float rotY = AngleNormalize(CManager::GetCamera()->GetRotation().y + HALF_D3DXPI);
	posAnim.x = m_pos.x + sinf(rotY) * PRESSANIM_DISTANCE;
	posAnim.y = m_pos.y + PRESSANIM_POSY;
	posAnim.z = m_pos.z + cosf(rotY) * PRESSANIM_DISTANCE;
	m_pPressAnim->SetPosition(posAnim);
	
	// デバック表示=================================================================================
	CDebugProc* pDebugProc = CManager::GetDebugProc();
	pDebugProc->Print("R体力 : %f\n", m_fLife);
	pDebugProc->Print("Rplayerの位置 : (%.2f, %.2f, %.2f)\n", m_pos.x, m_pos.y, m_pos.z);
	pDebugProc->Print("Rplayer移動量 : (%.2f, %.2f, %.2f)\n", m_move.x, m_move.y, m_move.z);
	pDebugProc->Print("ベースプレイヤー間の距離 : %.2f\n", m_fDistance);
}

//=============================
// 描画処理
//=============================
void CRightPlayer::Draw(void)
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

#ifndef ENABLE_MULTITARGETRENDERING
	CCamera* pCamera = CManager::GetCamera();
	LPDIRECT3DSURFACE9 pRenderDef, pZBuffDef;
	D3DVIEWPORT9 viewportDef;
	D3DXMATRIX mtxView, mtxProjectionDef;

	// 現在の状態を保存
	pDevice->GetRenderTarget(0, &pRenderDef);	// レンダリングターゲット
	pDevice->GetDepthStencilSurface(&pZBuffDef);	// Zバッファ
	pDevice->GetViewport(&viewportDef);				// ビューポート
	pDevice->GetTransform(D3DTS_VIEW, &mtxView);	// ビューマトリックス
	pDevice->GetTransform(D3DTS_PROJECTION, &mtxProjectionDef);	// プロジェクションマトリックス

	// レンダリングターゲットの変更
	pRenderer->ChangeTarget(pCamera->GetPosV(), pCamera->GetPosR(), pCamera->GetVecU());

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

	// レンダリング状態を元に戻す
	pDevice->SetRenderTarget(0, pRenderDef);	// レンダリングターゲット
	pDevice->SetDepthStencilSurface(pZBuffDef);	// Zバッファ
	pDevice->SetViewport(&viewportDef);				// ビューポート
	pDevice->SetTransform(D3DTS_VIEW, &mtxView);	// ビューマトリックス
	pDevice->SetTransform(D3DTS_PROJECTION, &mtxProjectionDef);	// プロジェクションマトリックス

#endif
}

//=============================
// 障害物との衝突判定
//=============================
bool CRightPlayer::CollisionObsculate(D3DXVECTOR3 pos, D3DXVECTOR3 posOld)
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
				bOneCollision = pObsculate->CollisionOther(&pos, posOld, COLLISION_SIZE * 0.5f, COLLISION_HEIGHT);	// 当たり判定
				if (bOneCollision == true)
				{
					m_move *= -1.0f;
					bCollision = true;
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
void CRightPlayer::DisLife(int nAttack)
{
#ifdef ENABLE_DAMAGE
	if (m_damageState == DAMAGESTATE_NONE)
	{ // 通常状態の場合のみダメージを受ける
		CManager::GetSound()->Play(CSound::SE_DAMAGE);
		// 体力を減らす
		m_fLife -= (float)nAttack;
		// ステートを切り替える
		SetState(DAMAGESTATE_DAMAGE, DAMAGE_TIME);
		// ダメージを受けた際のUIを生成
		CLifeUI::Create(m_pos, COLOR_RED, CLifeUI::TYPE_DIS, nAttack);
	}
#endif // ENABLE_DAMAGE

	if (m_fLife < 0.0f)
	{ // 体力が尽きた場合
		CManager::GetSound()->Play(CSound::SE_BOMB);
		SetState(DAMAGESTATE_OVERHEAT, 0);	// オーバーヒート状態に設定
		m_pMotion->Set(MOTIONTYPE_NUTORAL, true, FRAME);
		CParticle::Create(m_pos, CParticle::TYPE_SMOKE, COLOR_ORANGE, LR_PARTICLE_LIFE);
	}
}

//=============================
// 体力回復処理
//=============================
void CRightPlayer::Recover(int nRecover)
{
	// 体力を回復する
	m_fLife += (float)nRecover;
	// 回復した際のUIを生成
	CLifeUI::Create(m_pos, COLOR_GREEN, CLifeUI::TYPE_ADD, nRecover);

	if (m_fLife >= LIFE_LR)
	{ // 基準値を越えた場合補正
		m_fLife = LIFE_LR;
	}
}

//=============================
// 体力回復処理[自動用]
//=============================
void CRightPlayer::Recover(float fRecover)
{
	m_fLife += fRecover;
	if (m_fLife >= LIFE_LR)
	{
		m_fLife = LIFE_LR;
	}
}

////=============================
//// ノックバック処理
////=============================
//void CRightPlayer::KnockBack(void)
//{
//	if (m_bKnockback == false)
//	{
//		m_move.x *= -1.0f;
//		m_move.z *= -1.0f;
//		m_bKnockback = true;
//	}
//}

#ifdef ENEBLE_SWITCHING
//=============================
// 攻撃方法切り替え
//=============================
void CRightPlayer::SwitchingType(void)
{
	// 入力情報取得
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	int nLeft = pJoypad->GetVibrationLeft();	// 左側の振動値
	int nRight = pJoypad->GetVibrationRight();	// 右側の振動値
	nLeft += CROSS_VIBRATION;
	nRight += CROSS_VIBRATION;
	pJoypad->SetVibration(nLeft, nRight, 1);

	if (m_bSwiching == false)
	{ // 切り替え不可の場合は早期リターン
		CManager::GetSound()->Play(CSound::SE_NON_SWITCH_R);
		return;
	}

	// 種類に応じて切り替え
	if (m_attackType == ATTACKTYPE_GREEN)
	{
		m_attackType = ATTACKTYPE_VIOLET;
		CParticle::Create(PARTICLE_POS_LR, CParticle::TYPE_CRASH, COLOR_VIOLETENEMY, LR_PARTICLE_LIFE);
	}
	else if (m_attackType == ATTACKTYPE_VIOLET)
	{
		m_attackType = ATTACKTYPE_GREEN;
		CParticle::Create(PARTICLE_POS_LR, CParticle::TYPE_CRASH, COLOR_GREENENEMY, LR_PARTICLE_LIFE);
	}
	CManager::GetSound()->Play(CSound::SE_SWITCH_R);
	m_nSwitchCounter = SWITCHING_INTERVAL;
	m_bSwiching = false;

	// チュートリアル中のみ特殊操作を追加
	if (CManager::GetMode() == CScene::MODE_TUTORIAL)
	{
		CTutorialUI* pTutorialUI = static_cast<CTutorial*>(CManager::GetScene())->GetTutorialUI();
		if (pTutorialUI->GetPhase() == CTutorialUI::PHASE_COLORCHANGE)
		{
			pTutorialUI->AddChangeCounter(1);	// 切り替え回数を追加
			pTutorialUI->ResetBalloon(m_nIdx);	// 吹き出しをリセット
			pTutorialUI->SetBalloon(CTutorialUI::BALLOON_017, m_nIdx);	// 吹き出しを変更
		}
	}
}
#endif // ENEBLE_SWITCHING

//=============================
// タイトル処理
//=============================
void CRightPlayer::UpdateTitle(void)
{

}

//=============================
// チュートリアル処理
//=============================
void CRightPlayer::UpdateTutorial(void)
{
	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CTutorial* pTutorial = static_cast<CTutorial*>(pScene);

	if (pTutorial->GetState() == CGame::STATE_CLEAR || pTutorial->GetState() == CGame::STATE_LOSER)
	{ // 終了状態で早期リターン
		return;
	}

	// デバッグ表示情報
	CDebugProc* pDebugProc = CManager::GetDebugProc();

	// プレイヤー情報を取得
	CBasePlayer* pBasePlayer = pTutorial->GetBasePlayer();
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();	// 位置
	CLeftPlayer* pLeftPlayer = pTutorial->GetLeftPlayer();
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();	// 位置

	// 三角形情報を取得
	CTriangle* pTriangle = pTutorial->GetTriangle();

	// メッシュフィールド情報を取得
	CMeshField* pMeshField = pTutorial->GetMeshField();

#ifdef ENEBLE_SWITCHING
	// 切り替え間隔の更新
	Switching();
#endif // ENEBLE_SWITCHING

	// オーバーヒート状態の場合
	if (m_damageState == DAMAGESTATE_OVERHEAT)
	{
		// オーバーヒート処理
		OverHeat();
		return;	// 早期リターン
	}

	// 体力自動回復
	Recover(RECOVER_ALWAYS);

	// 移動処理
	if (pTutorial->GetTutorialUI()->GetState() != CTutorialUI::STATE_STOP)
	{
		Move();
	}

	// 攻撃管理
	if (m_attackState == ATTACKSTATE_NONE && pTutorial->GetTutorialUI()->GetState() != CTutorialUI::STATE_STOP)
	{
		// モーションの管理
		MotionStandard();

		if (pTutorial->GetTutorialUI()->GetState() == CTutorialUI::STATE_ALL)
		{
			// 攻撃処理
			Attack(pTriangle);
		}
	}

	// ダメージステート管理
	DamageStateManager();

	// オブジェクト3Dとの当たり判定
	CollisionMesh(pMeshField);

#ifndef ENABLE_PLAYERMANAGER
	// ベースプレイヤーとの距離を設定
	DistanceToBase(posBase);
#endif

#ifdef ENABLE_MAPEDITER

#else
	// 円周上で行動範囲を制限
	RadiusLimit(pBasePlayer);
#endif // ENABLE_MAPEDITER

#ifndef ENABLE_PLAYERMANAGER
	// player間の衝突判定
	ClashPlayer(pLeftPlayer);

#ifdef ENABLE_CROSS
	// 交差判定
	CrossPlayer(pLeftPlayer, pBasePlayer);

	// Bplayerとの交差判定
	CrossBase(pLeftPlayer, pBasePlayer, pTriangle);
#endif // DEBUG
#endif

	// 汎用的な要素の更新処理
	GenericUpdate();

#ifdef ENABLE_MAPEDITER

#else
	// 障害物との判定
	bool bCollision = CollisionObsculate(m_pos, m_posOld);
	if (bCollision == true)
	{
		m_bKnockback = true;
	}
#endif

	// アタックステート管理
	AttackStateManager(pTriangle);

	// 振動管理
	VibrationManager(pLeftPlayer, pBasePlayer);

	// 有効攻撃表示管理
	m_pPressAnim->SetDisp(pTriangle->GetEnemyCollision());

#ifndef ENABLE_PLAYERMANAGER
	// 角度管理処理
	AngleManager(pLeftPlayer, pBasePlayer); 
#endif
}

//=============================
// ゲーム処理
//=============================
void CRightPlayer::UpdateGame(void)
{
	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CGame* pGame = static_cast<CGame*>(pScene);

	if (pGame->GetState() == CGame::STATE_CLEAR || pGame->GetState() == CGame::STATE_LOSER || pGame->GetEneblePause() == true)
	{ // 終了状態で早期リターン
		return;
	}

	// デバッグ表示情報
	CDebugProc* pDebugProc = CManager::GetDebugProc();

	// プレイヤー情報を取得
	CBasePlayer* pBasePlayer = pGame->GetBasePlayer();
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();	// 位置
	CLeftPlayer* pLeftPlayer = pGame->GetLeftPlayer();
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();	// 位置

	// 三角形情報を取得
	CTriangle* pTriangle = pGame->GetTriangle();

	// メッシュフィールド情報を取得
	CMeshField* pMeshField = pGame->GetMeshField();

#ifdef ENEBLE_SWITCHING
// 切り替え間隔の更新
	Switching();
#endif // ENEBLE_SWITCHING

	// オーバーヒート状態の場合
	if (m_damageState == DAMAGESTATE_OVERHEAT)
	{
		// オーバーヒート処理
		OverHeat();
		return;	// 早期リターン
	}

	// 体力自動回復
	Recover(RECOVER_ALWAYS);

	// 移動を管理
	Move();

	// 攻撃管理
	if (m_attackState == ATTACKSTATE_NONE)
	{
		// モーションの管理
		MotionStandard();

		// 攻撃処理
		Attack(pTriangle);
	}

	// ダメージステート管理
	DamageStateManager();

	// オブジェクト3Dとの当たり判定
	CollisionMesh(pMeshField);

#ifndef ENABLE_PLAYERMANAGER
	// ベースプレイヤーとの距離を設定
	DistanceToBase(posBase);
#endif

#ifdef ENABLE_MAPEDITER
	
#else
	// 円周上で行動範囲を制限
	RadiusLimit(pBasePlayer);
#endif // ENABLE_MAPEDITER

#ifndef ENABLE_PLAYERMANAGER
	// player間の衝突判定
	ClashPlayer(pLeftPlayer);

#ifdef ENABLE_CROSS
	// 交差判定
	CrossPlayer(pLeftPlayer, pBasePlayer);

	// Bplayerとの交差判定
	CrossBase(pLeftPlayer, pBasePlayer, pTriangle);
#endif // DEBUG
#endif

	// 汎用的な要素の更新処理
	GenericUpdate();

#ifdef ENABLE_MAPEDITER

#else
	// 障害物との判定
	bool bCollision = CollisionObsculate(m_pos, m_posOld);
	if (bCollision == true)
	{
		m_bKnockback = true;
	}
#endif

	// アタックステート管理
	AttackStateManager(pTriangle);

	// 振動管理
	VibrationManager(pLeftPlayer, pBasePlayer);

	// 有効攻撃表示管理
	m_pPressAnim->SetDisp(pTriangle->GetEnemyCollision());

#ifndef ENABLE_PLAYERMANAGER
	// 角度管理処理
	AngleManager(pLeftPlayer, pBasePlayer);
#endif
}

//=============================
// リザルト処理
//=============================
void CRightPlayer::UpdateResult(void)
{
	// 汎用更新処理
	GenericUpdate();

	// メッシュとの判定
	CollisionMesh(static_cast<CResult*>(CManager::GetScene())->GetMeshField());
}

//=============================
// プレイヤーの色を自動変更
//=============================
void CRightPlayer::ColorChanger(void)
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
// 移動処理
//=============================
void CRightPlayer::Move(void)
{
	// カメラ取得
	CCamera* pCamera = CManager::GetCamera();
	D3DXVECTOR3 rotCamera = pCamera->GetRotation();

	// スティックの角度を取得
	float fRotDiffKey = 0.0f;	// キー入力時の角度補正計算用
	float fRotDiffPad = 0.0f;	// ジョイパッド入力時の角度補正計算用

	// 移動管理
	D3DXVECTOR3 moveDirection = INIT_D3DVEC3;	// 移動方向の設定
	float fMoveDirection = 0.0f;	// 移動方向の管理

	float fAngle = 0.0f;	// 角度管理

	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	if (m_bKnockback == true)
	{ // ノックバック中は処理を受け付けない
		m_nKnockbackCounter++;
		if (m_nKnockbackCounter >= KNOCKBACK_COUNTER)
		{ // 一定時間経過
			m_bKnockback = false;
			m_nKnockbackCounter = 0;
		}
	}
	else if (pJoypad->GetRightStickValue(&moveDirection.x, &moveDirection.z) == true)
	{ // ジョイパッド[LSTICK]の移動管理
		float fMove = sqrtf((float)(moveDirection.x * moveDirection.x + moveDirection.z * moveDirection.z)) * m_fSpeed;
		fAngle = atan2f(-(float)(moveDirection.x), (float)(moveDirection.z));
		fAngle = AngleNormalize(rotCamera.y - fAngle);

		m_move.x += sinf(fAngle) * fMove;
		m_move.z += cosf(fAngle) * fMove;
	}
	else if (pKeyboard->GetPress(DIK_J) == true)	// 右に移動
	{ // キーボード[IJKL]の移動管理
		moveDirection.x = -1.0f;
		if (pKeyboard->GetPress(DIK_I) == true)	// 奥に移動
		{
			fAngle = AngleNormalize(rotCamera.y - D3DX_PI / 4);
			m_move.x += sinf(fAngle) * m_fSpeed;
			m_move.z += cosf(fAngle) * m_fSpeed;
			moveDirection.z = 1.0f;
		}
		else if (pKeyboard->GetPress(DIK_K) == true)	// 手前に移動
		{
			fAngle = AngleNormalize(rotCamera.y + D3DX_PI / 4);
			m_move.x -= sinf(fAngle) * m_fSpeed;
			m_move.z -= cosf(fAngle) * m_fSpeed;
			moveDirection.z = -1.0f;
		}
		else
		{
			m_move.x -= cosf(rotCamera.y) * m_fSpeed;
			m_move.z += sinf(rotCamera.y) * m_fSpeed;
		}
	}
	else if (pKeyboard->GetPress(DIK_L) == true)	// 左に移動
	{
		moveDirection.x = 1.0f;
		if (pKeyboard->GetPress(DIK_I) == true)	// 奥に移動
		{
			fAngle = AngleNormalize(rotCamera.y - D3DX_PI / 4);
			m_move.x += cosf(fAngle) * m_fSpeed;
			m_move.z -= sinf(fAngle) * m_fSpeed;
			moveDirection.z = 1.0f;
		}
		else if (pKeyboard->GetPress(DIK_K) == true)	// 手前に移動
		{
			fAngle = AngleNormalize(rotCamera.y + D3DX_PI / 4);
			m_move.x += cosf(fAngle) * m_fSpeed;
			m_move.z -= sinf(fAngle) * m_fSpeed;
			moveDirection.z = -1.0f;
		}
		else
		{
			m_move.x += cosf(rotCamera.y) * m_fSpeed;
			m_move.z -= sinf(rotCamera.y) * m_fSpeed;
		}
	}
	else if (pKeyboard->GetPress(DIK_I) == true)	// 奥に移動
	{
		m_move.x += sinf(rotCamera.y) * m_fSpeed;
		m_move.z += cosf(rotCamera.y) * m_fSpeed;
		moveDirection.z = 1.0f;
	}
	else if (pKeyboard->GetPress(DIK_K) == true)	// 手前に移動
	{
		m_move.x -= sinf(rotCamera.y) * m_fSpeed;
		m_move.z -= cosf(rotCamera.y) * m_fSpeed;
		moveDirection.z = -1.0f;
	}

	// 移動方向の正規化
	D3DXVec3Normalize(&moveDirection, &moveDirection);

	// 移動状態の管理
	fMoveDirection = sqrtf(moveDirection.x * moveDirection.x + moveDirection.z * moveDirection.z);

	// 移動中の場合
	if (fMoveDirection != 0.0f)
	{ // 移動中
		m_rotDest.y = atan2f(-moveDirection.x, -moveDirection.z) + rotCamera.y;		// 目的地への向き
		m_rotDest.y = AngleNormalize(m_rotDest.y);
		// 目的向きに移動方向を合わせる
		moveDirection.x = sinf(m_rotDest.y) * -fMoveDirection;
		moveDirection.z = cosf(m_rotDest.y) * -fMoveDirection;
	}
}

//=============================
// 攻撃処理
//=============================
void CRightPlayer::Attack(CTriangle* pTriangle)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	if ((pJoypad->GetTrigger(CInputJoypad::JOYKEY_RB) == true
		|| pJoypad->GetTrigger(CInputJoypad::JOYKEY_RT) == true
		|| pKeyboard->GetTrigger(DIK_RSHIFT) == true))
	{ // RB/RTが押された
		switch (m_attackType)
		{
		case ATTACKTYPE_GREEN:	// 緑
			m_pMotion->Set(MOTIONTYPE_ATTACK, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_ATTACK_R);
			m_attackState = ATTACKSTATE_GREEN; // 緑攻撃状態に設定
			pTriangle->SetCollision(m_nIdx, CTriangle::INFO_GREEN);
			break;

		case ATTACKTYPE_VIOLET:	// 紫
			m_pMotion->Set(MOTIONTYPE_ATTACK, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_ATTACK_R);
			m_attackState = ATTACKSTATE_VIOLET;	// 紫攻撃状態に設定
			pTriangle->SetCollision(m_nIdx, CTriangle::INFO_VIOLET);
			break;
		}
	}
}

//=============================
// 攻撃状態切り替え処理
//=============================
void CRightPlayer::Switching(void)
{
	if (m_bSwiching == false)
	{
		m_nSwitchCounter--;	// 切り替え間隔を減算
		if (m_nSwitchCounter <= 0)
		{ // 一定時間経過で切り替え可能に変更
			m_bSwiching = true;	// 攻撃方法切り替え
			m_nSwitchCounter = 0;
		}
	}
}

//=============================
// ダメージステート管理処理
//=============================
void CRightPlayer::DamageStateManager(void)
{
	if (m_damageState != DAMAGESTATE_NONE)
	{ // 特殊状態
		m_nCntState--;	// カウンターの減算
		if (m_nCntState < 0)
		{ // 一定時間経過後に通常に戻す
			if (m_damageState == DAMAGESTATE_STAR)
			{
				CManager::GetSound()->Stop(CSound::SE_INVINCIBLE_R);
			}
			m_nCntState = 0;
			m_damageState = DAMAGESTATE_NONE;
		}
	}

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
// アタックステート管理処理
//=============================
void CRightPlayer::AttackStateManager(CTriangle* pTriangle)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	if (m_attackState != ATTACKSTATE_NONE)
	{ // 攻撃継続時間を加算
		m_nAttackCounter++;
		switch (m_attackState)
		{
		case ATTACKSTATE_GREEN:	// 緑
			CParticle::Create(m_pos, CParticle::TYPE_FIREFLOWER, COLOR_GREENENEMY, ATTACKEFFECT_LIFE, true);
			break;

		case ATTACKSTATE_VIOLET:	// 紫
			CParticle::Create(m_pos, CParticle::TYPE_FIREFLOWER, COLOR_VIOLETENEMY, ATTACKEFFECT_LIFE, true);
			break;
		}
	}
	else
	{
		m_nAttackCounter--;
		if (m_nAttackCounter <= 0)
		{
			m_nAttackCounter = 0;
		}
	}
	if ((m_nAttackCounter >= ATTACKTIME	// 一定時間経過で攻撃解除
		|| (pKeyboard->GetRelease(DIK_RSHIFT) == true		// Rshiftを離す
			|| (pJoypad->GetRelease(CInputJoypad::JOYKEY_RB) == true && pJoypad->GetPress(CInputJoypad::JOYKEY_RT) == false)	// RBを離す&&RTが押されていない
			|| (pJoypad->GetRelease(CInputJoypad::CInputJoypad::JOYKEY_RT) == true && pJoypad->GetPress(CInputJoypad::JOYKEY_RB) == false)))	// RTを離す&&LBが押されていない
		&& m_attackState != ATTACKSTATE_NONE)
	{ // モーション終了&&攻撃状態
		m_attackState = ATTACKSTATE_NONE;
		pTriangle->SetCollision(m_nIdx, CTriangle::INFO_NONE);
		// モーション切り替え
		MotionAbnormal();
		CManager::GetSound()->Stop(CSound::SE_ATTACK_R);
	}
}

//=============================
// オーバーヒート処理
//=============================
void CRightPlayer::OverHeat(void)
{
	m_fLife += RECOVER_OVERHEAT;	// 体力を回復
	// モデルの色を灰色に変更
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{ // 色を赤に変更
		m_apModel[nCntModel]->SetColor(CModel::COLORTYPE_CHANGE, COLOR_OVERHEAT);
	}

	// 体力が上限に達したら復帰
	if (m_fLife >= LIFE_LR)
	{
		m_fLife = LIFE_LR;
		SetState(DAMAGESTATE_NONE, 0);	// 通常状態に設定
		// モーション設定
		MotionAbnormal();
	}
}

//=============================
// モーション切り替え[通常時]
//=============================
void CRightPlayer::MotionStandard(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	if (pJoypad->GetRightStickAnyTrigger() == true || pKeyboard->GetIJKLTrigger() == true)
	{ // 移動開始
		m_pMotion->Set(MOTIONTYPE_MOVE, true, FRAME);
		CManager::GetSound()->Play(CSound::SE_MOVE_R);
	}
	else if (pJoypad->GetRightStickAnyRelease() == true || pKeyboard->GetIJKLRelease() == true)
	{ // 移動終了
		m_pMotion->Set(MOTIONTYPE_NUTORAL, true, FRAME);
		CManager::GetSound()->Stop(CSound::SE_MOVE_R);
	}
}

//=============================
// モーション切り替え[復帰時]
//=============================
void CRightPlayer::MotionAbnormal(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	D3DXVECTOR3 moveDirection = INIT_D3DVEC3;
	
	if (pJoypad->GetRightStickValue(&moveDirection.x, &moveDirection.z) == true
		|| pKeyboard->GetPress(DIK_I) == true
		|| pKeyboard->GetPress(DIK_J) == true
		|| pKeyboard->GetPress(DIK_K) == true
		|| pKeyboard->GetPress(DIK_L) == true)
	{
		m_pMotion->Set(MOTIONTYPE_MOVE, true, FRAME);
		CManager::GetSound()->Play(CSound::SE_MOVE_R);
	}
	else
	{
		m_pMotion->Set(MOTIONTYPE_NUTORAL, true, FRAME);
	}
}

#ifndef ENABLE_PLAYERMANAGER
//=============================
// プレイヤー同士の衝突
//=============================
void CRightPlayer::ClashPlayer(CLeftPlayer* pLeftPlayer)
{
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	// player間の衝突判定
	float fDistance = ((posLeft.x - m_pos.x) * (posLeft.x - m_pos.x)) + ((posLeft.z - m_pos.z) * (posLeft.z - m_pos.z));
	fDistance = sqrtf(fDistance);
	if (fDistance <= COLLISION_SIZE && m_bJump == false && m_bKnockback == false)
	{
		m_move.x *= ENABLE_KNOCKBACK_SPEED;
		m_move.y = ENABLE_KNOCKBACK_JUMP;
		m_move.z *= ENABLE_KNOCKBACK_SPEED;
		m_pos = m_posOld;
		m_bKnockback = true;
		m_bJump = true;
#ifdef ENEBLE_SWITCHING
		SwitchingType();
		pLeftPlayer->SwitchingType();
#endif // ENEBLE_SWITCHING
	}
}

//=============================
// プレイヤーの交差判定
//=============================
void CRightPlayer::CrossPlayer(CLeftPlayer* pLeftPlayer, CBasePlayer* pBasePlayer)
{
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	D3DXVECTOR3 vecLine = m_pos - posLeft;
	D3DXVECTOR3 vecToPos = posBase - posLeft;
	if (sqrtf((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z)) < CROSS_LENGTH)
	{ // 交差
		m_move.x *= ENABLE_KNOCKBACK_SPEED;
		m_move.y = ENABLE_KNOCKBACK_JUMP;
		m_move.z *= ENABLE_KNOCKBACK_SPEED;
		m_bKnockback = true;
		m_bJump = true;
#ifdef ENEBLE_SWITCHING
		SwitchingType();
		pLeftPlayer->SwitchingType();
#endif // ENEBLE_SWITCHING
	}
}

//=============================
// 中点との距離による移動制限
//=============================
void CRightPlayer::CrossBase(CLeftPlayer* pLeftPlayer, CBasePlayer* pBasePlayer, CTriangle* pTriangle)
{
	D3DXVECTOR3 posCenter = pTriangle->GetVertical();	// LRの中点を取得
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();	// Bplayerの位置
	float fDistance = sqrtf(((posCenter.x - posBase.x) * (posCenter.x - posBase.x)) + ((posCenter.z - posBase.z) * (posCenter.z - posBase.z)));
	if (fDistance <= CROSS_LENGTH && m_bJump == false && m_bKnockback == false)
	{
		m_move.x *= ENABLE_KNOCKBACK_SPEED;
		m_move.y = ENABLE_KNOCKBACK_JUMP;
		m_move.z *= ENABLE_KNOCKBACK_SPEED;
		m_bKnockback = true;
		m_bJump = true;
#ifdef ENEBLE_SWITCHING
		SwitchingType();
		pLeftPlayer->SwitchingType();
		m_pos = m_posOld;
		pLeftPlayer->SetPosition(pLeftPlayer->GetPositionOld());
#endif // ENEBLE_SWITCHING
	}
}
#endif

//=============================
// メッシュフィールドとの判定
//=============================
void CRightPlayer::CollisionMesh(CMeshField* pMeshField)
{
	float fHeight = pMeshField->GetHeight(m_pos);
	if (m_bJump == false || fHeight >= m_pos.y)
	{
		m_pos.y = fHeight;
		m_bJump = false;
	}
}

#ifndef ENABLE_PLAYERMANAGER
//=============================
// Bplayerとの距離
//=============================
void CRightPlayer::DistanceToBase(D3DXVECTOR3 posBase)
{
	m_fDistance = ((m_pos.x - posBase.x) * (m_pos.x - posBase.x)) + ((m_pos.z - posBase.z) * (m_pos.z - posBase.z));
	m_fDistance = sqrtf(m_fDistance);
}
#endif

//=============================
// 円周上で行動範囲制限
//=============================
void CRightPlayer::RadiusLimit(CBasePlayer* pBasePlayer)
{
	float fRadius = pBasePlayer->GetRadius();	// 行動範囲
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	if (m_fDistance >= fRadius)
	{ // Lプレイヤーの円周上より外側にいたら補正
		float fMove = atan2f(m_pos.x - posBase.x, m_pos.z - posBase.z);	// 角度設定
		fMove = AngleNormalize(fMove);
		m_pos.x = fRadius * sinf(fMove) + posBase.x;	// 円周上に補正
		m_pos.z = fRadius * cosf(fMove) + posBase.z;	// 円周上に補正 

		// 2点間の距離を再設定
		m_fDistance = ((m_pos.x - posBase.x) * (m_pos.x - posBase.x)) + ((m_pos.z - posBase.z) * (m_pos.z - posBase.z));
		m_fDistance = sqrtf(m_fDistance);
	}
}

//=============================
// ジョイパッドの振動管理
//=============================
void CRightPlayer::VibrationManager(CLeftPlayer* pLeftPlayer, CBasePlayer* pBasePlayer)
{
	// 入力情報取得
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	int nLeft = pJoypad->GetVibrationLeft();	// 左側の振動値
	int nRight = pJoypad->GetVibrationRight();	// 右側の振動値

	// Rplayer情報を元に設定
	if (m_attackState != ATTACKSTATE_NONE)
	{ // 攻撃中
		nRight += ATTACK_VIBRATION;
	}
	if (m_damageState == DAMAGESTATE_DAMAGE)
	{ // 被弾中
		nRight += DAMAGE_VIBRATION;
	}
	else if (m_damageState == DAMAGESTATE_OVERHEAT)
	{ // オーバーヒート中
		nRight += OVERHEART_VIBRATION;
	}
	if (GetSmokeGenerate() == true)
	{ // 煙生成中
		nRight += SMOKE_VIBRATION;
	}

	// Lplayer情報を元に設定
	if (pLeftPlayer->GetAttackState() != CLeftPlayer::ATTACKSTATE_NONE)
	{ // 攻撃中
		nLeft += ATTACK_VIBRATION;
	}
	if (pLeftPlayer->GetDamageState() == CLeftPlayer::DAMAGESTATE_DAMAGE)
	{ // 被弾中
		nLeft += DAMAGE_VIBRATION;
	}
	else if (pLeftPlayer->GetDamageState() == CLeftPlayer::DAMAGESTATE_OVERHEAT)
	{
		nLeft += OVERHEART_VIBRATION;
	}
	if (pLeftPlayer->GetSmokeGenerate() == true)
	{ // 煙生成中
		nLeft += SMOKE_VIBRATION;
	}

	// Bplayer情報を元に設定
	if (pBasePlayer->GetDamageState() == CBasePlayer::DAMAGESTATE_DAMAGE)
	{ // 被弾中
		nLeft += DAMAGE_VIBRATION;
		nRight += DAMAGE_VIBRATION;
	}
	if (pBasePlayer->GetSmokeGenerate() == true)
	{ // 煙生成中
		nLeft += SMOKE_VIBRATION;
		nRight += SMOKE_VIBRATION;
	}

	// 振動の設定
	pJoypad->SetVibration(nLeft, nRight, 1);
	CManager::GetDebugProc()->Print("vib %d, %d\n", nLeft, nRight);
}

//=============================
// 汎用的な更新処理
//=============================
void CRightPlayer::GenericUpdate(void)
{
	// 重力
	m_move.y -= GRAVITY;

	// 位置の更新
	m_pos += m_move;

	// Rplayerの方向を補正
	float fRotDiffKey = AngleNormalize(m_rotDest.y - m_rot.y);	// 差分を計算
	m_rot.y += (fRotDiffKey)*CORRECTION_ROT;
	m_rot.y = AngleNormalize(m_rot.y);

	// 移動量の更新
	m_move.x += (0.0f - m_move.x) * CORRECTION_MOVE;
	m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;
	m_move.z += (0.0f - m_move.z) * CORRECTION_MOVE;
}

//=============================
// 煙生成処理
//=============================
void CRightPlayer::SmokeGenerator(void)
{
	if ((int)(m_fLife) <= LR_SMOKE_START)
	{ // 規定体力以下で煙を生成
		m_nSmokeInterval = (int)(m_fLife) * 2;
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

#ifndef ENABLE_PLAYERMANAGER
//=============================
// 角度管理処理
//=============================
void CRightPlayer::AngleManager(CLeftPlayer* pLeftPlayer, CBasePlayer* pBasePlayer)
{
	float cosB = 0.0f;	// <LBRを格納
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	D3DXVECTOR3 posRight = m_pos;
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	float LR = sqrtf(((posLeft.x - posRight.x) * (posLeft.x - posRight.x)) + ((posLeft.z - posRight.z) * (posLeft.z - posRight.z)));	// LR
	float RB = sqrtf(((posRight.x - posBase.x) * (posRight.x - posBase.x)) + ((posRight.z - posBase.z) * (posRight.z - posBase.z)));	// RB
	float LB = sqrtf(((posLeft.x - posBase.x) * (posLeft.x - posBase.x)) + ((posLeft.z - posBase.z) * (posLeft.z - posBase.z)));	// BL
	
	// 余弦定理を利用
	cosB = (LB * LB + RB*RB - LR*LR)/(2.0f * LB * RB);
	cosB = AngleNormalize(cosB);
	if (cosB <= ANGLE_MAX)
	{ // 角度が開きすぎた場合補正
		//pLeftPlayer->KnockBack();
		//KnockBack();
	}

	CManager::GetDebugProc()->Print("LR = %f\n", LR);
	CManager::GetDebugProc()->Print("RB = %f\n", RB);
	CManager::GetDebugProc()->Print("LB = %f\n", LB);
	CManager::GetDebugProc()->Print("cosB = %f\n", cosB);
}
#endif