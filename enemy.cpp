//========================================================
// 
// 敵処理[enemy.cpp]
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "enemy.h"
#include "enemy_running.h"
#include "enemy_bomb.h"
#include "enemy_burning.h"
#include "enemy_patrol.h"
#include "enemy_escapist.h"
#include "leftplayer.h"
#include "rightplayer.h"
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
#include "meshcylinder.h"
#include "lifeUI.h"
#include "meshfield.h"
#include "obsculate.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "credit.h"
#include "particle.h"
#include "score.h"
#include "homing.h"
#include "polygon3D.h"
#include "baseplayer.h"
#include "effect.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================
#define MOVE_ANGLE		(0.98f)	// ベースプレイヤーが移動する角度
#define BASE_SPEED		(8.25f)	// ベースプレイヤーの移動速度
#define MOVE_RANGE		(TRIANGLE_RANGE * 0.5f * 0.75f)	// 追従距離
#define FLOATING		(100.0f)	// 浮遊距離
#define LR_DISTANCE		(150.0f)	// LRプレイヤー間の距離
#define STOP_LINE		(200.0f)	// 中点と一定距離になったら移動停止
#define GENERATE_SIZE	(50.0f)	// 生成位置のサイズ
#define PARTICLE_LIFE	(30)	// パーティクル継続時間
#define DAMAGE_SCORE	(1)		// 体力減算時にスコア加算値
#define LIGHTNING_SCORE	(10)	// ライトニング攻撃でのスコア加算値
#define BOMB_SCORE		(20)	// ボム攻撃でのスコア加算値
#define APPEAR_HEIGHT	(950.0f)	// 出現高度
#define DAMAGE_INTERVAL	(5)		// ダメージ状態継続時間
#define HOMING_POS		(D3DXVECTOR3(0.0f, 150.0f, 0.0f))	// ホーミング生成位置
#define ARROW_TEXTURE	("data\\TEXTURE\\ufo_UI\\ufoUI_001.png")	// 敵位置表示矢印のテクスチャ名
#define ARROW_SIZE		(30.0f)	// 敵位置表示のサイズ
#define ARROW_HEIGHT	(100.0f)	// 敵位置表示の高度
#define DISTANCE1		(1500.0f)	// 軌跡生成距離Lv.01[遠い]
#define DISTANCE2		(1000.0f)	// 軌跡生成距離Lv.02[普通]
#define DISTANCE3		(500.0f)	// 軌跡生成距離Lv.03[近い]
#define TRAJECTORY1		(480)		// 軌跡生成間隔Lv.01[遠い]
#define TRAJECTORY2		(240)		// 軌跡生成間隔Lv.02[普通]
#define TRAJECTORY3		(120)		// 軌跡生成間隔Lv.03[近い]
#define EFFECT_LIFE		(100)		// エフェクト寿命
#define POINT_RUNNING	(50)		// UFO追従死亡時の加算
#define POINT_BOMB		(75)		// 爆発死亡時の加算
#define POINT_BURNING	(250)		// 高速燃焼死亡時の加算
#define POINT_PATROL	(100)		// 巡回死亡時の加算
#define POINT_ESCAPE	(500)		// 逃亡死亡時の加算
#define TITLE_STARTX	(100.0f)	// タイトル用敵生成位置[X]
#define TITLE_SPACEX	(150.0f)	// タイトル用敵生成間隔[X]
#define TITLE_STARTZ	(600.0f)	// タイトル用敵生成位置[Z]
#define TITLE_SPACEZ	(250.0f)	// タイトル用敵生成間隔[Z]
#define LIGHT_DAMAGE	(30)		// 通常攻撃
#define HEAVY_DAMAGE	(10)		// 強攻撃
#define RED_TIME		(10)		// 赤く変化している時間

//=============================
// 静的メンバ変数宣言
//=============================
int CEnemy::m_nNumAll = 0;	// 総数
int CEnemy::m_nGenerateInterval = 0;	// 生成間隔
int CEnemy::m_nGenerateCounter = 0;		// 生成カウンター
D3DXVECTOR3 CEnemy::m_posNext = INIT_D3DVEC3;	// 次の敵生成位置
const char* CEnemy::m_apScriptsName[CEnemy::TYPE_MAX] =	// スクリプト名
{
	"data\\SCRIPTS\\enemy000.txt",
	"data\\SCRIPTS\\enemy001.txt",
	"data\\SCRIPTS\\enemy002.txt",
	"data\\SCRIPTS\\enemy003.txt",
	"data\\SCRIPTS\\enemy004.txt",
};

//=============================
// コンストラクタ
//=============================
CEnemy::CEnemy(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_pos = INIT_D3DVEC3;	// モデルの位置
	m_rot = INIT_D3DVEC3;	// モデルの向き
	memset(&m_apModel[0], NULL, sizeof m_apModel);	// モデルのポインタ
	m_nNumModel = 0;					// モデル総数
	m_pShadow = NULL;					// 影情報
	m_pMotion = NULL;					// モーション情報
	m_type = TYPE_RUNNING;				// 種類
	m_colorType = COLORTYPE_GREEN;		// 色ごとの種類
	m_state = STATE_APPEAR;				// 状態
	m_damageState = DAMAGESTATE_NONE;	// ダメージ情報
	m_nDamageCounter = 0;				// ダメージ状態継続時間
	m_colorState = COLORSTATE_NONE;		// ダメージ時の色管理
	m_nColorCounter = 0;				// ダメージ時の色管理カウンター
	m_nLife = 0;						// 体力
	m_bJump = true;						// ジャンプ状態管理
	m_col = COLOR_GREENENEMY;			// 色
	m_pHoming = NULL;					// ホーミング情報
	m_bHoming = false;					// ホーミング状態
	m_nTrajectoryCounter = 0;			// 軌跡生成間隔カウンター
	m_nTrajectoryInterval = 0;			// 軌跡生成間隔
	m_nNumAll++;						// 総数の加算
}

//=============================
// デストラクタ
//=============================
CEnemy::~CEnemy()
{
}

//=============================
// 敵生成処理
//=============================
CEnemy* CEnemy::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type)
{
	CEnemy* pEnemy = NULL;	// オブジェクトへのポインタを用意
	if (pEnemy == NULL)
	{ // NULLが設定できている場合
		pEnemy = new CEnemy;
		if (pEnemy != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pEnemy->Init(pos, rot, type);

			return pEnemy;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CEnemy::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type)
{
	// 初期化
	m_pos = pos;	// 位置
	m_rot = rot;	// 向き
	m_type = type;	// 種類
	m_damageState = DAMAGESTATE_NONE;	// ダメージ状態
	m_colorType = (COLORTYPE)(rand() % (int)COLORTYPE_MAX);	// 色の種類
	
	// モデル自体の色を変更
	SetColor();

	// 種類設定
	SetType(TYPE_ENEMY);

	// モデルの読み込み
	CTextReader* pText = new CTextReader;
	pText->Load(m_apScriptsName[type]);		// ファイル読み込み
	m_nNumModel = pText->GetNumModel();		// モデル総数取得

	// モデルの用意
	for (int nModel = 0; nModel < m_nNumModel; nModel++)
	{
		D3DXVECTOR3 pos = pText->GetPosition(nModel);	// 位置取得
		D3DXVECTOR3 rot = pText->GetRotation(nModel);	// 角度取得
		char* pFileName = pText->GetFileName(nModel);	// モデルファイル名取得
		m_apModel[nModel] = CModel::Create(pos, rot, pFileName);	// モデル生成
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
			m_apModel[nModel]->SetParent(m_apModel[nParent]);	// 対象へのポインタを設定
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
		Info = pText->GetInfo(nCntMotion);	// モーション情報取得
		m_pMotion->SetInfo(Info);	// モーション情報設定
	}

	// モーションの設定
	m_pMotion->Set(MOTIONTYPE_MOVE, false, 0);

	// テキストの破棄
	delete pText;
	pText = NULL;

	// ホーミングの生成
	m_pHoming = CHoming::Create(HOMING_POS, COLOR_RED);
	m_bHoming = false;

	// 軌跡生成間隔の設定
	m_nTrajectoryInterval = TRAJECTORY3;

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CEnemy::Uninit(void)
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
	if (m_pShadow != NULL)
	{
		m_pShadow = NULL;
	}

	// ホーミングの破棄
	if (m_pHoming != NULL)
	{
		m_pHoming->Uninit();
		m_pHoming = NULL;
	}

	m_nNumAll--;	// 総数の減算
}

//=============================
// 更新処理
//=============================
void CEnemy::Update(void)
{
	// Bplayer情報
	CBasePlayer* pBasePlayer = NULL;

	// メッシュフィールド情報
	CMeshField* pMeshField = NULL;

	// ポーズ情報
	bool bPause = false;

	// 影の更新
	switch (CManager::GetMode())
	{
	case CScene::MODE_TITLE:	// タイトル
		pMeshField = static_cast<CTitle*>(CManager::GetScene())->GetMeshField();
		break;

	case CScene::MODE_TUTORIAL:	// チュートリアル
		pBasePlayer = static_cast<CTutorial*>(CManager::GetScene())->GetBasePlayer();
		pMeshField = static_cast<CTutorial*>(CManager::GetScene())->GetMeshField();
		// 軌跡更新処理
		TrajectoryUpdate(pBasePlayer, bPause); 
		break;

	case CScene::MODE_GAME:		// ゲーム
		pBasePlayer = static_cast<CGame*>(CManager::GetScene())->GetBasePlayer();
		pMeshField = static_cast<CGame*>(CManager::GetScene())->GetMeshField();
		bPause = static_cast<CGame*>(CManager::GetScene())->GetEneblePause();
		// 軌跡更新処理
		TrajectoryUpdate(pBasePlayer, bPause); 
		break;

	case CScene::MODE_RESULT:	// リザルト
		pBasePlayer = static_cast<CResult*>(CManager::GetScene())->GetBasePlayer();
		pMeshField = static_cast<CResult*>(CManager::GetScene())->GetMeshField();
		break;

	case CScene::MODE_RANKING:	// ランキング

		break;

	case CScene::MODE_CREDIT:	// クレジット
		pBasePlayer = static_cast<CCredit*>(CManager::GetScene())->GetBasePlayer();
		pMeshField = static_cast<CCredit*>(CManager::GetScene())->GetMeshField();
		break;
	}

	if (pMeshField != NULL)
	{ // 影の更新処理
		m_pShadow->SetPosition(m_pos, m_rot, pMeshField);
	}

	// ダメージステート管理
	DamageStateManager();

	// モーションの更新
	m_pMotion->Update();

	// ホーミングの更新
	m_pHoming->Update(m_pos);
}

//=============================
// 描画処理
//=============================
void CEnemy::Draw(void)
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
		if (m_apModel[nCntModel] != NULL && m_colorState == COLORSTATE_CHANGE)
		{
			m_apModel[nCntModel]->Draw();
		}
		else if (m_apModel[nCntModel] != NULL)
		{ // 使用されていた場合
			// モデルの描画
			m_apModel[nCntModel]->Draw(CObject::TYPE_ENEMY, m_col);
		}
	}

	// ホーミングの描画
	if (m_bHoming == true)
	{
		m_pHoming->Draw();
	}
}

//=============================
// ホーミング設定
//=============================
void CEnemy::SetHoming(bool bHoming) 
{
	m_bHoming = bHoming; 
}

//=============================
// モーション設定
//=============================
void CEnemy::SetMotion(MOTIONTYPE type, bool bBrend, int nBrendFrame)
{
	// モーションの設定
	m_pMotion->Set(type, bBrend, nBrendFrame);
}

//=============================
// 体力減少処理
//=============================
void CEnemy::DisLife(int nAttack, DAMAGETYPE damageType, bool bPenetration)
{
	CScore* pScore = NULL;	// スコア情報
	CSound* pSound = CManager::GetSound();	// サウンド情報

	if (CManager::GetMode() == CScene::MODE_GAME)
	{ // ゲームのスコアに干渉
		pScore = static_cast<CGame*>(CManager::GetScene())->GetScore();
	}
	else if (CManager::GetMode() == CScene::MODE_TUTORIAL)
	{ // チュートリアルのスコアに干渉
		pScore = static_cast<CTutorial*>(CManager::GetScene())->GetScore();
	}
	else
	{
		return;
	}
	
	if ((m_damageState == DAMAGESTATE_DAMAGE || m_damageState == DAMAGESTATE_HEAVYDAMAGE) && bPenetration == false)
	{ // ダメージ状態&&非貫通の場合早期リターン
		return;
	}

	// 体力を減らす
	m_nLife -= nAttack;

	// ダメージを受けた際のUIを生成し、ダメージ状態に変更
	CLifeUI::Create(m_pos, COLOR_RED, CLifeUI::TYPE_DIS, nAttack);
	if (nAttack == 1)
	{
		m_damageState = DAMAGESTATE_DAMAGE;
	}
	else
	{
		m_damageState = DAMAGESTATE_HEAVYDAMAGE;
	}
	m_nDamageCounter = DAMAGE_INTERVAL;

	// スコアを加算
	pScore->Add(nAttack * 2);

	if (m_nLife <= 0)
	{ // 体力が尽きた場合
		m_nLife = 0;
		pSound->Play(CSound::SE_BOMB);
		// 死亡状態に設定
		m_damageState = DAMAGESTATE_DEATH;
		// 攻撃方法によって異なるパーティクル生成
		switch (damageType)
		{
		case DAMAGETYPE_GREEN:	// 緑攻撃で死亡
			CParticle::Create(m_pos, CParticle::TYPE_SMOKE, COLOR_GREENENEMY, PARTICLE_LIFE);
			break;

		case DAMAGETYPE_VIOLET:	// 紫攻撃で死亡
			CParticle::Create(m_pos, CParticle::TYPE_SMOKE, COLOR_VIOLETENEMY, PARTICLE_LIFE, true);
			break;
		}

		// 敵の種類に応じて死亡時のポイントを変更
		switch (m_type)
		{
		case TYPE_RUNNING:	// TYPE_RUNNING
			pScore->Add(POINT_RUNNING);
			break;

		case TYPE_BOMB:		// TYPE_BOMB
			pScore->Add(POINT_BOMB);
			break;

		case TYPE_BURNING:	// TYPE_BURNING
			pScore->Add(POINT_BURNING);
			break;

		case TYPE_PATROL:	// TYPE_PATROL
			pScore->Add(POINT_PATROL);
			break;

		case TYPE_ESCAPE:	// TYPE_ESCAPE
			pScore->Add(POINT_ESCAPE);
			break;
		}

		// 敵の破棄
		Release();
	}
}

//=============================
// 影生成処理
//=============================
void CEnemy::SetShadow(D3DXVECTOR3 pos, D3DXVECTOR3 rot, float fWidth, float fDepth)
{
	// 影の設定
	m_pShadow = CShadow::Create(CShadow::TYPE_CIRCLE, pos, rot, fWidth, fDepth);
}

//=============================
// 破棄処理
//=============================
void CEnemy::Release(void) 
{
	// 自身の破棄
	CObject::Release();

	// 影の破棄
	m_pShadow->Release();
}

//=============================
// 敵生成処理
//=============================
void CEnemy::Generator(void)
{
	m_nGenerateCounter++;	// 敵生成間隔のカウントアップ
	if (m_nGenerateInterval < m_nGenerateCounter)
	{ // 規定フレーム経過
		m_nGenerateCounter = 0;

		// 敵の種類をランダムで設定
		int nType = rand() % (int)CEnemy::TYPE_MAX;
		switch (nType)
		{
		case CEnemy::TYPE_RUNNING:	// RUNNING
			CRunning::Create(m_posNext, INIT_D3DVEC3, CEnemy::TYPE_RUNNING);
			break;

		case CEnemy::TYPE_BOMB:	// BOMB
			CBomb::Create(m_posNext, INIT_D3DVEC3, CEnemy::TYPE_BOMB);
			break;

		case CEnemy::TYPE_BURNING:	// BURNING
			CBurning::Create(m_posNext, INIT_D3DVEC3, CEnemy::TYPE_BURNING);
			break;

		case CEnemy::TYPE_PATROL:	// PATROL
			CPatrol::Create(m_posNext, INIT_D3DVEC3, CEnemy::TYPE_PATROL);
			break;

		case CEnemy::TYPE_ESCAPE:	// ESCAPE
			CEscapist::Create(m_posNext, INIT_D3DVEC3, CEnemy::TYPE_ESCAPE);
			break;
		}

		m_posNext = D3DXVECTOR3(GENERATOR.x, APPEAR_HEIGHT, GENERATOR.z);	// 次の配置位置を格納
	}
}

//=============================
// 敵生成処理のクリア
//=============================
void CEnemy::ResetCounter(void)
{
	m_nGenerateCounter = 0;
	m_posNext = D3DXVECTOR3(GENERATOR.x, APPEAR_HEIGHT, GENERATOR.z);	// 次の配置位置を格納
}

//=============================
// タイトル用演出の敵設置処置
//=============================
void CEnemy::SetTitle(void)
{
	// 情報格納先
	CRunning* pRunning = NULL;
	CBomb* pBomb = NULL;
	CBurning* pBurning = NULL;
	CPatrol* pPatrol = NULL;
	CEscapist* pEscapist = NULL;

	for (int nCntEnemy = 0; nCntEnemy < TYPE_MAX; nCntEnemy++)
	{ // 不要な要素を破棄しながら生成
		switch (nCntEnemy)
		{
		case CEnemy::TYPE_RUNNING:	// running
			pRunning = CRunning::Create(D3DXVECTOR3(TITLE_STARTX + nCntEnemy * TITLE_SPACEX, 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_RUNNING);
			pRunning->SetColorType(COLORTYPE_GREEN);
			pRunning->SetMotion(CEnemy::MOTIONTYPE_NUTORAL, false, 0);
			pRunning->DestroyCylinder();
			pRunning = NULL;	// 情報のクリア
			pRunning = CRunning::Create(D3DXVECTOR3(-(TITLE_STARTX + nCntEnemy * TITLE_SPACEX), 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_RUNNING);
			pRunning->SetColorType(COLORTYPE_VIOLET);
			pRunning->SetMotion(CEnemy::MOTIONTYPE_NUTORAL, false, 0);
			pRunning->DestroyCylinder();
			pRunning = NULL;	// 情報のクリア
			break;

		case CEnemy::TYPE_BOMB:	// bomb
			pBomb = CBomb::Create(D3DXVECTOR3(TITLE_STARTX + nCntEnemy * TITLE_SPACEX, 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_BOMB);
			pBomb->SetColorType(COLORTYPE_GREEN);
			pBomb->SetMotion(CEnemy::MOTIONTYPE_NUTORAL, false, 0);
			pBomb->DestroyCylinder();
			pBomb = NULL;	// 情報のクリア
			pBomb = CBomb::Create(D3DXVECTOR3(-(TITLE_STARTX + nCntEnemy * TITLE_SPACEX), 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_BOMB);
			pBomb->SetColorType(COLORTYPE_VIOLET);
			pBomb->SetMotion(CEnemy::MOTIONTYPE_NUTORAL, false, 0);
			pBomb->DestroyCylinder();
			pBomb = NULL;	// 情報のクリア
			break;

		case CEnemy::TYPE_BURNING:	// burning
			pBurning = CBurning::Create(D3DXVECTOR3(TITLE_STARTX + nCntEnemy * TITLE_SPACEX, 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_BURNING);
			pBurning->SetColorType(COLORTYPE_GREEN);
			pBurning->SetMotion(CEnemy::MOTIONTYPE_NUTORAL, false, 0);
			pBurning->DestroyCylinder();
			pBurning = NULL;	// 情報のクリア
			pBurning = CBurning::Create(D3DXVECTOR3(-(TITLE_STARTX + nCntEnemy * TITLE_SPACEX), 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_BURNING);
			pBurning->SetColorType(COLORTYPE_VIOLET);
			pBurning->SetMotion(CEnemy::MOTIONTYPE_NUTORAL, false, 0);
			pBurning->DestroyCylinder();
			pBurning = NULL;	// 情報のクリア
			break;

		case CEnemy::TYPE_PATROL:	// patrol
			pPatrol = CPatrol::Create(D3DXVECTOR3(TITLE_STARTX + nCntEnemy * TITLE_SPACEX, 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_PATROL);
			pPatrol->SetPosition(D3DXVECTOR3(TITLE_STARTX + nCntEnemy * TITLE_SPACEX, 50.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)));
			pPatrol->SetColorType(COLORTYPE_GREEN);
			pPatrol->SetMotion(CEnemy::MOTIONTYPE_NUTORAL, false, 0);
			pPatrol->DestroyCylinder();
			pPatrol = NULL;	// 情報のクリア
			pPatrol = CPatrol::Create(D3DXVECTOR3(-(TITLE_STARTX + nCntEnemy * TITLE_SPACEX), 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_PATROL);
			pPatrol->SetPosition(D3DXVECTOR3(-(TITLE_STARTX + nCntEnemy * TITLE_SPACEX), 50.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)));
			pPatrol->SetColorType(COLORTYPE_VIOLET);
			pPatrol->SetMotion(CEnemy::MOTIONTYPE_NUTORAL, false, 0);
			pPatrol->DestroyCylinder();
			pPatrol = NULL;	// 情報のクリア
			break;

		case CEnemy::TYPE_ESCAPE:	// escape
			pEscapist = CEscapist::Create(D3DXVECTOR3(TITLE_STARTX + nCntEnemy * TITLE_SPACEX, 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_ESCAPE);
			pEscapist->SetColorType(COLORTYPE_GREEN);
			pEscapist->SetMotion(CEnemy::MOTIONTYPE_NUTORAL, false, 0);
			pEscapist->DestroyCylinder();
			pEscapist = NULL;	// 情報のクリア
			pEscapist = CEscapist::Create(D3DXVECTOR3(-(TITLE_STARTX + nCntEnemy * TITLE_SPACEX), 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_ESCAPE);
			pEscapist->SetColorType(COLORTYPE_VIOLET);
			pEscapist->SetMotion(CEnemy::MOTIONTYPE_NUTORAL, false, 0);
			pEscapist->DestroyCylinder();
			pEscapist = NULL;	// 情報のクリア
			break;
		}
	}
}

//=============================
// リザルト用演出の敵設置処置
//=============================
void CEnemy::SetResult(void)
{
	// 情報格納先
	CRunning* pRunning = NULL;
	CBomb* pBomb = NULL;
	CBurning* pBurning = NULL;
	CPatrol* pPatrol = NULL;
	CEscapist* pEscapist = NULL;
	float fSpeed = 1.5f;	// 速度管理

	for (int nCntEnemy = 0; nCntEnemy < TYPE_MAX-1; nCntEnemy++)
	{ // 不要な要素を破棄しながら生成
		switch (nCntEnemy)
		{
		case CEnemy::TYPE_RUNNING:	// running
			pRunning = CRunning::Create(D3DXVECTOR3(TITLE_STARTX + nCntEnemy * TITLE_SPACEX, 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_RUNNING);
			pRunning->SetColorType(COLORTYPE_GREEN);
			pRunning->SetMotion(CEnemy::MOTIONTYPE_MOVE, false, 0);
			pRunning->DestroyCylinder();
			pRunning = NULL;	// 情報のクリア
			pRunning = CRunning::Create(D3DXVECTOR3(-(TITLE_STARTX + nCntEnemy * TITLE_SPACEX), 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_RUNNING);
			pRunning->SetColorType(COLORTYPE_VIOLET);
			pRunning->SetMotion(CEnemy::MOTIONTYPE_MOVE, false, 0);
			pRunning->DestroyCylinder();
			pRunning = NULL;	// 情報のクリア
			break;

		case CEnemy::TYPE_BOMB:	// bomb
			pBomb = CBomb::Create(D3DXVECTOR3(TITLE_STARTX + nCntEnemy * TITLE_SPACEX, 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_BOMB);
			pBomb->SetColorType(COLORTYPE_GREEN);
			pBomb->SetMotion(CEnemy::MOTIONTYPE_MOVE, false, 0);
			pBomb->DestroyCylinder();
			pBomb = NULL;	// 情報のクリア
			pBomb = CBomb::Create(D3DXVECTOR3(-(TITLE_STARTX + nCntEnemy * TITLE_SPACEX), 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_BOMB);
			pBomb->SetColorType(COLORTYPE_VIOLET);
			pBomb->SetMotion(CEnemy::MOTIONTYPE_MOVE, false, 0);
			pBomb->DestroyCylinder();
			pBomb = NULL;	// 情報のクリア
			break;

		case CEnemy::TYPE_BURNING:	// burning
			pBurning = CBurning::Create(D3DXVECTOR3(TITLE_STARTX + nCntEnemy * TITLE_SPACEX, 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_BURNING);
			pBurning->SetColorType(COLORTYPE_GREEN);
			pBurning->SetMotion(CEnemy::MOTIONTYPE_MOVE, false, 0);
			pBurning->DestroyCylinder();
			pBurning->SetSpeed(fSpeed);
			pBurning = NULL;	// 情報のクリア
			pBurning = CBurning::Create(D3DXVECTOR3(-(TITLE_STARTX + nCntEnemy * TITLE_SPACEX), 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_BURNING);
			pBurning->SetColorType(COLORTYPE_VIOLET);
			pBurning->SetMotion(CEnemy::MOTIONTYPE_MOVE, false, 0);
			pBurning->DestroyCylinder();
			pBurning->SetSpeed(fSpeed);
			pBurning = NULL;	// 情報のクリア
			break;

		case CEnemy::TYPE_PATROL:	// patrol
			pPatrol = CPatrol::Create(D3DXVECTOR3(TITLE_STARTX + nCntEnemy * TITLE_SPACEX, 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_PATROL);
			pPatrol->SetPosition(D3DXVECTOR3(TITLE_STARTX + nCntEnemy * TITLE_SPACEX, 50.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)));
			pPatrol->SetColorType(COLORTYPE_GREEN);
			pPatrol->SetMotion(CEnemy::MOTIONTYPE_MOVE, false, 0);
			pPatrol->DestroyCylinder();
			pPatrol = NULL;	// 情報のクリア
			pPatrol = CPatrol::Create(D3DXVECTOR3(-(TITLE_STARTX + nCntEnemy * TITLE_SPACEX), 0.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)), INIT_D3DVEC3, CEnemy::TYPE_PATROL);
			pPatrol->SetPosition(D3DXVECTOR3(-(TITLE_STARTX + nCntEnemy * TITLE_SPACEX), 50.0f, TITLE_STARTZ + (nCntEnemy * TITLE_SPACEZ)));
			pPatrol->SetColorType(COLORTYPE_VIOLET);
			pPatrol->SetMotion(CEnemy::MOTIONTYPE_MOVE, false, 0);
			pPatrol->DestroyCylinder();
			pPatrol = NULL;	// 情報のクリア
			break;
		}
	}
}

//=============================
// 軌跡更新処理
//=============================
void CEnemy::TrajectoryUpdate(CBasePlayer* pBasePlayer, bool bPause)
{
	if (pBasePlayer == NULL || bPause == true)
	{ // プレイヤーがいない場合早期リターン
		return;
	}

	// 距離に応じて生成間隔を変更
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	float fDistanceBase = ((m_pos.x - posBase.x) * (m_pos.x - posBase.x)) + ((m_pos.z - posBase.z) * (m_pos.z - posBase.z));
	fDistanceBase = sqrtf(fDistanceBase);	// Bplayerとの距離
	if (fDistanceBase < DISTANCE3)
	{
		m_nTrajectoryInterval = TRAJECTORY3;
	}
	else if (fDistanceBase < DISTANCE2)
	{
		m_nTrajectoryInterval = TRAJECTORY2;
	}
	else
	{
		m_nTrajectoryInterval = TRAJECTORY1;
	}

	// 軌跡生成処理
	TrajectoryCreate(pBasePlayer);
}

//=============================
// 軌跡生成処理
//=============================
void CEnemy::TrajectoryCreate(CBasePlayer* pBasePlayer)
{
	if (pBasePlayer == NULL)
	{
		return;
	}

	m_nTrajectoryCounter++;	// カウンターを加算
	if (m_nTrajectoryCounter > m_nTrajectoryInterval)
	{ // カウンターを超過した場合生成
		// 移動量設定
		D3DXVECTOR3 move = pBasePlayer->GetPosition() - m_pos;
		D3DXVec3Normalize(&move, &move);

		// 敵の種類に応じて色を変化
		D3DXCOLOR color = COLOR_WHITE;
		switch (m_colorType)
		{
		case COLORTYPE_GREEN:	// 緑の敵
			color = COLOR_GREENENEMY;
			break;

		case COLORTYPE_VIOLET:	// 紫の敵
			color = COLOR_VIOLETENEMY;
			break;

		default:	// エラー
			break;
		}

		// エフェクト生成
		CEffect::Create(m_pos, move, color, CEffect::TYPE_001, EFFECT_LIFE, false, CEffect::STATE_BASEHOMING, EFFECT_SPEED);
		m_nTrajectoryCounter = 0;
	}
}

//=============================
// 色設定処理
//=============================
void CEnemy::SetColor(void)
{
	switch (m_colorType)
	{
	case COLORTYPE_GREEN:	// 緑
		m_col = COLOR_GREENENEMY;
		break;

	case COLORTYPE_VIOLET:	// 紫
		m_col = COLOR_VIOLETENEMY;
		break;
	}
}

//=============================
// ダメージステート管理処理
//=============================
void CEnemy::DamageStateManager(void)
{
	// モデルの色変更
	ColorStateManager();

	// ダメージ状態からの復帰
	if (m_damageState == DAMAGESTATE_DAMAGE || m_damageState == DAMAGESTATE_HEAVYDAMAGE)
	{
		m_nDamageCounter--;	// カウンターの減算

		if (m_nDamageCounter <= 0)
		{ // 下回ったら戻す
			m_damageState = DAMAGESTATE_NONE;
			m_nDamageCounter = 0;
		}
	}
}

//=============================
// 色管理処理
//=============================
void CEnemy::ColorStateManager(void)
{
	if (m_damageState == DAMAGESTATE_DAMAGE)
	{ // 弱攻撃を受けている
		m_nColorCounter++;
		if (m_nColorCounter >= LIGHT_DAMAGE && m_colorState == COLORSTATE_NONE)
		{ // 通常色で一定時間経過
			m_colorState = COLORSTATE_CHANGE;	// 色変更を設定
			m_nColorCounter = 0;
			CManager::GetSound()->Play(CSound::SE_DAMAGE);
		}
		else if (m_nColorCounter >= RED_TIME && m_colorState == COLORSTATE_CHANGE)
		{ // 変更状態で一定時間経過
			m_colorState = COLORSTATE_NONE;	// 通常状態に設定
			m_nColorCounter = 0;
		}
	}
	else if (m_damageState == DAMAGESTATE_HEAVYDAMAGE)
	{ // 強攻撃を受けている
		m_nColorCounter++;
		if (m_nColorCounter >= HEAVY_DAMAGE && m_colorState == COLORSTATE_NONE)
		{ // 通常色で一定時間経過
			m_colorState = COLORSTATE_CHANGE;	// 色変更を設定
			m_nColorCounter = 0;
		}
		else if (m_nColorCounter >= RED_TIME && m_colorState == COLORSTATE_CHANGE)
		{ // 変更状態で一定時間経過
			m_colorState = COLORSTATE_NONE;	// 通常状態に設定
			m_nColorCounter = 0;
		}
	}
	else if (m_damageState == DAMAGESTATE_NONE)
	{ // ダメージを受けていない
		m_nColorCounter = 0;
		m_colorState = COLORSTATE_NONE;	// 通常状態に設定
	}

	// モデルの色変更
	switch (m_colorState)
	{
	case COLORSTATE_NONE:	// 通常色
		// モデルの色をデフォルト変更
		for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
		{ // 色を赤に変更
			m_apModel[nCntModel]->SetColor(CModel::COLORTYPE_DEFAULT);
		}
		break;

	case COLORSTATE_CHANGE:	// 色変更
		// モデルの色を赤色に変更
		for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
		{ // 色を赤に変更
			m_apModel[nCntModel]->SetColor(CModel::COLORTYPE_CHANGE, COLOR_RED);
		}
		break;
	}
	
}