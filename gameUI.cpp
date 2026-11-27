//========================================================
// 
// ゲームUI処理[gameUI.cpp]
// Author : Kajino Hiyori _Create2026/07/27
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "gameUI.h"
#include "polygon2D.h"
#include "texture.h"
#include "manager.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "player_protocol.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "debugproc.h"
#include "input.h"

//=============================
// マクロ定義
//=============================
#define CHANGE_ALLUI	// 白色のUIの色を体力に応じて変更
#undef	CHANGE_ALLUI	// CHANGE_ALLUIを無効化
#define MAX_LIFE		(10)		// 体力の最大数
#define ALL_HEIGHT		(650.0f)	// UI全体の高度
#define RATE			(0.7f)		// UI全体の拡大率
// 基礎部分の情報
#define BASE_POS		(D3DXVECTOR3(640.0f, ALL_HEIGHT, 0.0f))	// 基礎部分の位置
#define BASE_WIDTH		(650.0f * RATE)	// 基礎部分の横幅
#define BASE_HEIGHT		(75.0f * RATE)		// 基礎部分の縦幅
// メーターの情報
#define LMETER_POS		(D3DXVECTOR3(50.0f, ALL_HEIGHT - 20.0f, 0.0f))	// Lメーターの位置
#define RMETER_POS		(D3DXVECTOR3(1230.0f, ALL_HEIGHT - 20.0f, 0.0f))	// Rメーターの位置
#define METER_RATE		(1.2f)		// メーターの拡大率
#define METER_WIDTH		(225.0f * METER_RATE)	// メーターの横幅
#define METER_HEIGHT	(METER_WIDTH)	// メーターの縦幅
// 切り替えゲージの情報
#define RSWITCH_POS		(D3DXVECTOR3(RMETER_POS.x, RMETER_POS.y, RMETER_POS.z))	// Rの切り替えゲージ位置
#define LSWITCH_POS		(D3DXVECTOR3(LMETER_POS.x, LMETER_POS.y, LMETER_POS.z))	// Lの切り替えゲージ位置
#define SWITCH_RATE		(0.9f)			// 切り替えの拡大率
#define SWITCH_WIDTH	(65.0f * SWITCH_RATE)	// 切り替えの横幅
#define SWITCH_HEIGHT	(SWITCH_WIDTH)			// 切り替えの縦幅
// 攻撃ゲージの情報
#define ATTACK_RATE		(1.5f)	// 攻撃ゲージの拡大率
#define ATTACK_WIDTH	(65.0f * ATTACK_RATE)	// 切り替えの横幅
#define ATTACK_HEIGHT	(ATTACK_WIDTH)			// 切り替えの縦幅
// 体力ゲージの情報
#define L_LIFEPOSX		(774.0f)	// 体力ゲージLの位置
#define R_LIFEPOSX		(506.0f)	// 体力ゲージRの位置
#define LIFE_POS		(D3DXVECTOR3(0.0f, ALL_HEIGHT - 4.0f, 0.0f))	// 体力ゲージの位置
#define LIFE_RATE		(0.66f)				// 体力ゲージの拡大率
#define LIFE_WIDTH		(42.0f * LIFE_RATE)	// 体力ゲージの幅
#define LIFE_HEIGHT		(61.0f * 0.63f)	// 体力ゲージの高さ
#define LIFE_POSX		(LIFE_WIDTH + 3.25f)	// 体力ゲージの設置
// 色情報
#define BG_COL			(D3DXCOLOR(1.0f, 1.0f, 1.0f, 0.1f))	// 基礎背景の色
#define FRAME_COL		(D3DXCOLOR(1.0f, 1.0f, 1.0f, 0.5f))	// 基礎フレームの色
#define LWARNING_COL	(D3DXCOLOR(COLOR_CYAN.r, COLOR_CYAN.g, COLOR_CYAN.b, 0.2f))	// L_WARNINGの色
#define RWARNING_COL	(D3DXCOLOR(COLOR_ORANGE.r, COLOR_ORANGE.g, COLOR_ORANGE.b, 0.2f))	// R_WARNINGの色
#define NEEDLE_COL		(D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f))	// 針の色
#define LIFE_COL		(D3DXCOLOR(1.0f, 1.0f, 1.0f, 0.7f))	// 体力の色
#define SWITCH_G_COL	(D3DXCOLOR(COLOR_GREENENEMY.r, COLOR_GREENENEMY.g, COLOR_GREENENEMY.b, 0.5f))		// ATTACKTYPE_GREENの色
#define SWITCH_V_COL	(D3DXCOLOR(COLOR_VIOLETENEMY.r, COLOR_VIOLETENEMY.g, COLOR_VIOLETENEMY.b, 0.5f))	// ATTACKTYPE_VIOLETの色
#define CHANGE_YELLOW	(50)	// 色を黄色に変更
#define CHANGE_RED		(25)	// 色を赤に変更

//=============================
// 静的メンバ変数宣言
//=============================
const char* CGameUI::m_apFileName[CGameUI::TYPE_MAX] =
{
	"data\\TEXTURE\\UI\\UI_000.png",	// 基礎部分の背景
	"data\\TEXTURE\\UI\\UI_001.png",	// 基礎部分のフレーム
	"data\\TEXTURE\\UI\\UI_002.png",	// Rメーターの背景
	"data\\TEXTURE\\UI\\UI_003.png",	// Rメーターのオーバーヒートライン
#ifdef ENEBLE_SWITCHING
	"data\\TEXTURE\\UI\\UI_027.png",	// Rメーターの攻撃切り替えゲージ背景
	"data\\TEXTURE\\UI\\UI_028.png",	// Rメーターの攻撃切り替えゲージフレーム
#endif
	"data\\TEXTURE\\UI\\UI_027.png",	// Rメーターの攻撃時間背景
	"data\\TEXTURE\\UI\\UI_028.png",	// Rメーターの攻撃時間フレーム
	"data\\TEXTURE\\UI\\UI_004.png",	// Rメーターの針
	"data\\TEXTURE\\UI\\UI_005.png",	// Rメーターのフレーム
	"data\\TEXTURE\\UI\\UI_002.png",	// Lメーターの背景
	"data\\TEXTURE\\UI\\UI_006.png",	// Lメーターのオーバーヒートライン
#ifdef ENEBLE_SWITCHING
	"data\\TEXTURE\\UI\\UI_029.png",	// Lメーターの攻撃切り替えゲージ背景
	"data\\TEXTURE\\UI\\UI_030.png",	// Lメーターの攻撃切り替えゲージフレーム
#endif
	"data\\TEXTURE\\UI\\UI_029.png",	// Lメーターの攻撃時間背景
	"data\\TEXTURE\\UI\\UI_030.png",	// Lメーターの攻撃時間フレーム
	"data\\TEXTURE\\UI\\UI_004.png",	// Lメーターの針
	"data\\TEXTURE\\UI\\UI_005.png",	// Lメーターのフレーム
	"data\\TEXTURE\\UI\\UI_007.png",	// 右側の体力1
	"data\\TEXTURE\\UI\\UI_008.png",	// 右側の体力2
	"data\\TEXTURE\\UI\\UI_009.png",	// 右側の体力3
	"data\\TEXTURE\\UI\\UI_010.png",	// 右側の体力4
	"data\\TEXTURE\\UI\\UI_011.png",	// 右側の体力5
	"data\\TEXTURE\\UI\\UI_012.png",	// 右側の体力6
	"data\\TEXTURE\\UI\\UI_013.png",	// 右側の体力7
	"data\\TEXTURE\\UI\\UI_014.png",	// 右側の体力8
	"data\\TEXTURE\\UI\\UI_015.png",	// 右側の体力9
	"data\\TEXTURE\\UI\\UI_016.png",	// 右側の体力10
	"data\\TEXTURE\\UI\\UI_017.png",	// 左側の体力1
	"data\\TEXTURE\\UI\\UI_018.png",	// 左側の体力2
	"data\\TEXTURE\\UI\\UI_019.png",	// 左側の体力3
	"data\\TEXTURE\\UI\\UI_020.png",	// 左側の体力4
	"data\\TEXTURE\\UI\\UI_021.png",	// 左側の体力5
	"data\\TEXTURE\\UI\\UI_022.png",	// 左側の体力6
	"data\\TEXTURE\\UI\\UI_023.png",	// 左側の体力7
	"data\\TEXTURE\\UI\\UI_024.png",	// 左側の体力8
	"data\\TEXTURE\\UI\\UI_025.png",	// 左側の体力9
	"data\\TEXTURE\\UI\\UI_026.png",	// 左側の体力10
};

//=============================
// コンストラクタ
//=============================
CGameUI::CGameUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 中身のクリア
	m_fLeftNeedle = 0.0f;	// 表示中のLplayer体力
	m_fRightNeedle = 0.0f;	// 表示中のRplayer体力
	memset(&m_apPolygon[0], NULL, sizeof m_apPolygon);	// ポリゴン情報
}

//=============================
// デストラクタ
//=============================
CGameUI::~CGameUI()
{

}

//=============================
// 生成処理
//=============================
CGameUI* CGameUI::Create(void)
{
	CGameUI* pGameUI = NULL;
	if (pGameUI == NULL)
	{ // NULLが設定できている場合
		pGameUI = new CGameUI;
		if (pGameUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pGameUI->Init();

			// 種類設定
			pGameUI->SetType(TYPE_GAMEUI);

			return pGameUI;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CGameUI::Init(void)
{
	// ポリゴンの用意
	// 基礎部分
	m_apPolygon[TYPE_BASEBG] = CPolygon2D::Create(BASE_POS, BASE_WIDTH, BASE_HEIGHT, BG_COL);
	m_apPolygon[TYPE_BASEFRAME] = CPolygon2D::Create(BASE_POS, BASE_WIDTH, BASE_HEIGHT, FRAME_COL);
	// Rメーター部分
	m_apPolygon[TYPE_RMETERBG] = CPolygon2D::Create(RMETER_POS, METER_WIDTH, METER_HEIGHT, BG_COL, CPolygon2D::ROTATE);
	m_apPolygon[TYPE_RMETERWARNING] = CPolygon2D::Create(RMETER_POS, METER_WIDTH, METER_HEIGHT, RWARNING_COL, CPolygon2D::ROTATE);
#ifdef ENEBLE_SWITCHING
	m_apPolygon[TYPE_RSWITCHBG] = CPolygon2D::Create(RSWITCH_POS, SWITCH_WIDTH, SWITCH_HEIGHT, COLOR_VIOLET, CPolygon2D::RIGHT_BUTTON);
	m_apPolygon[TYPE_RSWITCHFRAME] = CPolygon2D::Create(RSWITCH_POS, SWITCH_WIDTH, SWITCH_HEIGHT, FRAME_COL, CPolygon2D::RIGHT_BUTTON);
#endif
	m_apPolygon[TYPE_RATTACKBG] = CPolygon2D::Create(RSWITCH_POS, ATTACK_WIDTH, ATTACK_HEIGHT, COLOR_VIOLET, CPolygon2D::RIGHT_BUTTON);
	m_apPolygon[TYPE_RATTACKFRAME] = CPolygon2D::Create(RSWITCH_POS, ATTACK_WIDTH, ATTACK_HEIGHT, FRAME_COL, CPolygon2D::RIGHT_BUTTON);
	m_apPolygon[TYPE_RNEEDLE] = CPolygon2D::Create(RMETER_POS, METER_WIDTH, METER_HEIGHT, NEEDLE_COL, CPolygon2D::ROTATE);
	m_apPolygon[TYPE_RNEEDLE]->SetRotation(D3DXVECTOR3(0.0f, 0.0f, -HALF_D3DXPI));
	m_apPolygon[TYPE_RMETERFRAME] = CPolygon2D::Create(RMETER_POS, METER_WIDTH, METER_HEIGHT, FRAME_COL, CPolygon2D::ROTATE);
	// Lメーター部分
	m_apPolygon[TYPE_LMETERBG] = CPolygon2D::Create(LMETER_POS, METER_WIDTH, METER_HEIGHT, BG_COL, CPolygon2D::ROTATE);
	m_apPolygon[TYPE_LMETERWARNING] = CPolygon2D::Create(LMETER_POS, METER_WIDTH, METER_HEIGHT, LWARNING_COL, CPolygon2D::ROTATE);
#ifdef ENEBLE_SWITCHING
	m_apPolygon[TYPE_LSWITCHBG] = CPolygon2D::Create(LSWITCH_POS, SWITCH_WIDTH, SWITCH_HEIGHT, COLOR_VIOLET, CPolygon2D::LEFT_BUTTON);
	m_apPolygon[TYPE_LSWITCHFRAME] = CPolygon2D::Create(LSWITCH_POS, SWITCH_WIDTH, SWITCH_HEIGHT, FRAME_COL, CPolygon2D::LEFT_BUTTON);
#endif
	m_apPolygon[TYPE_LATTACKBG] = CPolygon2D::Create(LSWITCH_POS, ATTACK_WIDTH, ATTACK_HEIGHT, COLOR_VIOLET, CPolygon2D::LEFT_BUTTON);
	m_apPolygon[TYPE_LATTACKFRAME] = CPolygon2D::Create(LSWITCH_POS, ATTACK_WIDTH, ATTACK_HEIGHT, FRAME_COL, CPolygon2D::LEFT_BUTTON);
	m_apPolygon[TYPE_LNEEDLE] = CPolygon2D::Create(LMETER_POS, METER_WIDTH, METER_HEIGHT, NEEDLE_COL, CPolygon2D::ROTATE);
	m_apPolygon[TYPE_LNEEDLE]->SetRotation(D3DXVECTOR3(0.0f, 0.0f, HALF_D3DXPI));
	m_apPolygon[TYPE_LMETERFRAME] = CPolygon2D::Create(LMETER_POS, METER_WIDTH, METER_HEIGHT, FRAME_COL, CPolygon2D::ROTATE);

	// 右側の体力ゲージを設定
	for (int nCntRLife = TYPE_RLIFE01; nCntRLife <= TYPE_RLIFE10; nCntRLife++)
	{   
		m_apPolygon[nCntRLife] = CPolygon2D::Create(D3DXVECTOR3(L_LIFEPOSX + (nCntRLife - TYPE_RLIFE01) * LIFE_POSX, LIFE_POS.y, LIFE_POS.z), LIFE_WIDTH, LIFE_HEIGHT, LIFE_COL, CPolygon2D::LEFT_MIDDLE);
	}

	// 左側の体力ゲージを設定
	for (int nCntLLife = TYPE_LLIFE01; nCntLLife <= TYPE_LLIFE10; nCntLLife++)
	{
		m_apPolygon[nCntLLife] = CPolygon2D::Create(D3DXVECTOR3(R_LIFEPOSX - (nCntLLife - TYPE_LLIFE01) * LIFE_POSX, LIFE_POS.y, LIFE_POS.z), LIFE_WIDTH, LIFE_HEIGHT, LIFE_COL, CPolygon2D::RIGHT_MIDDLE);
	}

	// テクスチャ指定
	CTexture* pTexture = CManager::GetTexture();
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		if (m_apPolygon[nCntType] != NULL)
		{
			int nIdx = pTexture->Register(m_apFileName[nCntType]);
			m_apPolygon[nCntType]->SetTextureIdx(nIdx);
		}
	}

	m_fLeftNeedle = LIFE_LR;
	m_fRightNeedle = LIFE_LR;
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CGameUI::Uninit(void)
{
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		if (m_apPolygon[nCntType] != NULL)
		{ // ポリゴンの終了処理
			m_apPolygon[nCntType]->Uninit();
			delete m_apPolygon[nCntType];
			m_apPolygon[nCntType] = NULL;
		}
	}
}

//=============================
// 更新処理
//=============================
void CGameUI::Update(void)
{
	// シーンごとに処理を変更
	switch (CManager::GetMode())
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
void CGameUI::Draw(void)
{
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		if (m_apPolygon[nCntType] != NULL)
		{ // ポリゴンの描画処理
			m_apPolygon[nCntType]->Draw();
		}
	}
}

//=============================
// チュートリアル処理
//=============================
void CGameUI::UpdateTutorial(void)
{
	// シーン情報取得
	CTutorial* pTutorial = static_cast<CTutorial*>(CManager::GetScene());

	// プレイヤー情報
	CBasePlayer* pBasePlayer = pTutorial->GetBasePlayer();
	CLeftPlayer* pLeftPlayer = pTutorial->GetLeftPlayer();
	CRightPlayer* pRightPlayer = pTutorial->GetRightPlayer();

	bool bPause = false;
	float fRate = 0.0f;	// 割合計算

	// Bplayerのゲージを更新
	UpdateBaseLife(pBasePlayer);

	// Lplayerのメーターを更新
	UpdateLeftLife(pLeftPlayer);

	// Rplayerのメーターを更新
	UpdateRightLife(pRightPlayer);

	// Lplayerの切り替えゲージを更新
	UpdateLeftSwitch(pLeftPlayer);

	// Rplayerの切り替えゲージを更新
	UpdateRightSwitch(pRightPlayer);

	// Lplayerの攻撃状態を管理
	UpdateLeftAttack(pLeftPlayer);

	// Rplayerの攻撃状態を管理
	UpdateRightAttack(pRightPlayer);

	// 色を変更
	ChangeColor(pBasePlayer->GetLife());
}

//=============================
// ゲーム処理
//=============================
void CGameUI::UpdateGame(void)
{
	// シーン情報取得
	CGame* pGame = static_cast<CGame*>(CManager::GetScene());
	
	// プレイヤー情報
	CBasePlayer* pBasePlayer = pGame->GetBasePlayer();
	CLeftPlayer* pLeftPlayer = pGame->GetLeftPlayer();
	CRightPlayer* pRightPlayer = pGame->GetRightPlayer();
	if (pBasePlayer == NULL)
	{
		// 色を変更
		ChangeColor(0);

		// Bplayerのゲージを更新
		UpdateBaseLife(pBasePlayer);

		return;
	}

	
	bool bPause = pGame->GetEneblePause();
	float fRate = 0.0f;	// 割合計算

	// Bplayerのゲージを更新
	UpdateBaseLife(pBasePlayer);

	// Lplayerのメーターを更新
	UpdateLeftLife(pLeftPlayer);

	// Rplayerのメーターを更新
	UpdateRightLife(pRightPlayer);

	// Lplayerの切り替えゲージを更新
	UpdateLeftSwitch(pLeftPlayer);
	
	// Rplayerの切り替えゲージを更新
	UpdateRightSwitch(pRightPlayer);

	// Lplayerの攻撃状態を管理
	UpdateLeftAttack(pLeftPlayer);
	
	// Rplayerの攻撃状態を管理
	UpdateRightAttack(pRightPlayer);

	// 色を変更
	ChangeColor(pBasePlayer->GetLife());
}

//=============================
// Bplayerの体力表示更新処理
//=============================
void CGameUI::UpdateBaseLife(CBasePlayer* pBasePlayer)
{
	int nBaseLife = 0;	// Bplayerの体力格納

	if (pBasePlayer == NULL)
	{
		nBaseLife = 0;	// 体力を0に更新
	}
	else
	{
		nBaseLife = pBasePlayer->GetLife();
	}

	float fRate = (float)nBaseLife / LIFE_BASE;	// 体力の割合
	float fTecX = 0.0f;	// テクスチャ読み込み幅

	// テクスチャ読み込み幅を設定
	int nRate = (int)(fRate * 10.0f);
	fTecX = (nBaseLife - nRate * 10) * 0.1f;
	float fWidth = LIFE_WIDTH;	// 幅

	// 左側を更新
	for (int nLife = TYPE_LLIFE01; nLife <= TYPE_LLIFE10; nLife++)
	{
		if (nLife < nRate + TYPE_LLIFE01)
		{ // ゲージ全体表示
			m_apPolygon[nLife]->SetTexMinWidth(0.0f);
			m_apPolygon[nLife]->SetWidth(fWidth);
		}
		else if (nLife == nRate + TYPE_LLIFE01)
		{ // ゲージ割合表示
			m_apPolygon[nLife]->SetTexMinWidth(1.0f - fTecX);
			m_apPolygon[nLife]->SetWidth(fWidth * fTecX);
		}
		else if (nLife > nRate + TYPE_LLIFE01)
		{ // ゲージ非表示
			m_apPolygon[nLife]->SetTexMinWidth(1.0f);
			m_apPolygon[nLife]->SetWidth(0.0f);
		}
	}

	// 右側を更新
	for (int nLife = TYPE_RLIFE01; nLife <= TYPE_RLIFE10; nLife++)
	{
		if (nLife < nRate + TYPE_RLIFE01)
		{ // ゲージ全体表示
			m_apPolygon[nLife]->SetTexMaxWidth(1.0f);
			m_apPolygon[nLife]->SetWidth(fWidth);
		}
		else if (nLife == nRate + TYPE_RLIFE01)
		{ // ゲージ割合表示
			m_apPolygon[nLife]->SetTexMaxWidth(fTecX);
			m_apPolygon[nLife]->SetWidth(fWidth * fTecX);
		}
		else if (nLife > nRate + TYPE_RLIFE01)
		{ // ゲージ非表示
			m_apPolygon[nLife]->SetTexMinWidth(0.0f);
			m_apPolygon[nLife]->SetWidth(0.0f);
		}
	}
}

//=============================
// Lplayerの体力表示更新処理
//=============================
void CGameUI::UpdateLeftLife(CLeftPlayer* pLeftPlayer)
{
	float fLeftLife = 0;
	if (pLeftPlayer == NULL)
	{
		fLeftLife = 0.0f;
	}
	else
	{
		fLeftLife = pLeftPlayer->GetLife();
	}

	float fRate = fLeftLife / LIFE_LR;
	fRate = AngleNormalize(fRate * HALF_D3DXPI);
	m_apPolygon[TYPE_LNEEDLE]->SetRotation(D3DXVECTOR3(0.0f, 0.0f, fRate));
}

//=============================
// Rplayerの体力表示更新処理
//=============================
void CGameUI::UpdateRightLife(CRightPlayer* pRightPlayer)
{
	float fRightLife = 0.0f;
	if (pRightPlayer == NULL)
	{
		fRightLife = 0.0f;
	}
	else
	{
		fRightLife = pRightPlayer->GetLife();
	}
	float fRate = fRightLife / LIFE_LR;
	fRate = AngleNormalize(fRate * -HALF_D3DXPI);
	m_apPolygon[TYPE_RNEEDLE]->SetRotation(D3DXVECTOR3(0.0f, 0.0f, fRate));
}

//=============================
// Lplayerの攻撃切り替え表示処理
//=============================
void CGameUI::UpdateLeftSwitch(CLeftPlayer* pLeftPlayer)
{
	float fSwitchHeight = SWITCH_HEIGHT;
	float fRate = 0.0f;
	if (pLeftPlayer == NULL)
	{
		fRate = 0.0f;
	}
	else
	{
		fRate =	(float)pLeftPlayer->GetSwitchCounter() / (float)SWITCHING_INTERVAL;
	}
	m_apPolygon[TYPE_LSWITCHBG]->SetHeight(fSwitchHeight * (1.0f - fRate));
	m_apPolygon[TYPE_LSWITCHBG]->SetTexMinHeight(fRate);
	switch (pLeftPlayer->GetAttackType())
	{ // 攻撃の種類に応じて色を変更
	case CLeftPlayer::ATTACKTYPE_GREEN:	// 緑
		m_apPolygon[TYPE_LSWITCHBG]->SetColor(SWITCH_V_COL);
		break;

	case CLeftPlayer::ATTACKTYPE_VIOLET:	// 紫
		m_apPolygon[TYPE_LSWITCHBG]->SetColor(SWITCH_G_COL);
		break;
	}
}

//=============================
// Rplayerの攻撃切り替え表示処理
//=============================
void CGameUI::UpdateRightSwitch(CRightPlayer* pRightPlayer)
{
	float fSwitchHeight = SWITCH_HEIGHT;
	float fRate = 0.0f;
	if (pRightPlayer == NULL)
	{
		fRate = 0.0f;
	}
	else
	{
		fRate = (float)pRightPlayer->GetSwitchCounter() / (float)SWITCHING_INTERVAL;
	}

	m_apPolygon[TYPE_RSWITCHBG]->SetHeight(fSwitchHeight * (1.0f - fRate));
	m_apPolygon[TYPE_RSWITCHBG]->SetTexMinHeight(fRate);
	switch (pRightPlayer->GetAttackType())
	{ // 攻撃の種類に応じて色を変更
	case CRightPlayer::ATTACKTYPE_GREEN:	// 緑
		m_apPolygon[TYPE_RSWITCHBG]->SetColor(SWITCH_V_COL);
		break;

	case CRightPlayer::ATTACKTYPE_VIOLET:	// 紫
		m_apPolygon[TYPE_RSWITCHBG]->SetColor(SWITCH_G_COL);
		break;
	}
}

//=============================
// Lplayerの攻撃状態表示処理
//=============================
void CGameUI::UpdateLeftAttack(CLeftPlayer* pLeftPlayer)
{
	float fAttackHeight = ATTACK_HEIGHT;
	float fRate = 0.0f;
	if (pLeftPlayer == NULL)
	{
		fRate = 0.0f;
	}
	else
	{
		fRate = (float)pLeftPlayer->GetAttackTime() / (float)ATTACKTIME;
	}
	m_apPolygon[TYPE_LATTACKBG]->SetHeight(fAttackHeight * (1.0f - fRate));
	m_apPolygon[TYPE_LATTACKBG]->SetTexMinHeight(fRate);
	switch (pLeftPlayer->GetAttackType())
	{ // 攻撃の種類に応じて色を変更
	case CLeftPlayer::ATTACKTYPE_GREEN:	// 緑
		m_apPolygon[TYPE_LATTACKBG]->SetColor(SWITCH_G_COL);
		break;

	case CLeftPlayer::ATTACKTYPE_VIOLET:	// 紫
		m_apPolygon[TYPE_LATTACKBG]->SetColor(SWITCH_V_COL);
		break;
	}
}

//=============================
// Rplayerの攻撃状態表示処理
//=============================
void CGameUI::UpdateRightAttack(CRightPlayer* pRightPlayer)
{
	float fAttackHeight = ATTACK_HEIGHT;
	float fRate = 0.0f;
	if (pRightPlayer == NULL)
	{
		fRate = 0.0f;
	}
	else
	{
		fRate = (float)pRightPlayer->GetAttackTime() / (float)ATTACKTIME;
	}
	m_apPolygon[TYPE_RATTACKBG]->SetHeight(fAttackHeight * (1.0f - fRate));
	m_apPolygon[TYPE_RATTACKBG]->SetTexMinHeight(fRate);
	switch (pRightPlayer->GetAttackType())
	{ // 攻撃の種類に応じて色を変更
	case CRightPlayer::ATTACKTYPE_GREEN:	// 緑
		m_apPolygon[TYPE_RATTACKBG]->SetColor(SWITCH_G_COL);
		break;

	case CRightPlayer::ATTACKTYPE_VIOLET:	// 紫
		m_apPolygon[TYPE_RATTACKBG]->SetColor(SWITCH_V_COL);
		break;
	}
}

//=============================
// Bplayerの体力に応じて色変更
//=============================
void  CGameUI::ChangeColor(int nLife)
{
	D3DXCOLOR col;	// 色を格納
	D3DXCOLOR colSet;	// 設定後の色を保存

	if (nLife >= CHANGE_YELLOW)
	{ // 白
		colSet = COLOR_WHITE;
	}
	else if (nLife >= CHANGE_RED)
	{ // 黄色
		colSet = COLOR_YELLOW;
	}
	else
	{ // 赤色
		colSet = COLOR_RED;
	}

	// 色を各ポリゴンに指定
#ifdef CHANGE_ALLUI
	// 色を取得
	col = m_apPolygon[TYPE_RMETERBG]->GetColor();
	col.r = colSet.r;
	col.g = colSet.g;
	col.b = colSet.b;
	m_apPolygon[TYPE_RMETERBG]->SetColor(col);

	// 色を取得
	col = m_apPolygon[TYPE_RSWITCHFRAME]->GetColor();
	col.r = colSet.r;
	col.g = colSet.g;
	col.b = colSet.b;
	m_apPolygon[TYPE_RSWITCHFRAME]->SetColor(col);

	for (int nRInfo = TYPE_RATTACKFRAME; nRInfo <= TYPE_RMETERFRAME; nRInfo++)
	{
		// 色を取得
		col = m_apPolygon[nRInfo]->GetColor();
		col.r = colSet.r;
		col.g = colSet.g;
		col.b = colSet.b;
		m_apPolygon[nRInfo]->SetColor(col);
	}

	col = m_apPolygon[TYPE_LMETERBG]->GetColor();
	col.r = colSet.r;
	col.g = colSet.g;
	col.b = colSet.b;
	m_apPolygon[TYPE_LMETERBG]->SetColor(col);

	col = m_apPolygon[TYPE_LSWITCHFRAME]->GetColor();
	col.r = colSet.r;
	col.g = colSet.g;
	col.b = colSet.b;
	m_apPolygon[TYPE_LSWITCHFRAME]->SetColor(col);

	for (int nLInfo = TYPE_LATTACKFRAME; nLInfo <= TYPE_LMETERFRAME; nLInfo++)
	{
		// 色を取得
		col = m_apPolygon[nLInfo]->GetColor();
		col.r = colSet.r;
		col.g = colSet.g;
		col.b = colSet.b;
		m_apPolygon[nLInfo]->SetColor(col);
	}
#endif // !CHANGE_ALLUI

	for (int nBG = TYPE_BASEBG; nBG <= TYPE_BASEFRAME; nBG++)
	{
		// 色を取得
		col = m_apPolygon[nBG]->GetColor();
		col.r = colSet.r;
		col.g = colSet.g;
		col.b = colSet.b;
		m_apPolygon[nBG]->SetColor(col);
	}

	// 右側の体力ゲージを設定
	for (int nCntRLife = TYPE_RLIFE01; nCntRLife <= TYPE_RLIFE10; nCntRLife++)
	{
		col = m_apPolygon[nCntRLife]->GetColor();
		col.r = colSet.r;
		col.g = colSet.g;
		col.b = colSet.b;
		m_apPolygon[nCntRLife]->SetColor(col);
	}

	// 左側の体力ゲージを設定
	for (int nCntLLife = TYPE_LLIFE01; nCntLLife <= TYPE_LLIFE10; nCntLLife++)
	{
		col = m_apPolygon[nCntLLife]->GetColor();
		col.r = colSet.r;
		col.g = colSet.g;
		col.b = colSet.b;
		m_apPolygon[nCntLLife]->SetColor(col);
	}
}
