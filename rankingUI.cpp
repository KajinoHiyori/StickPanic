//========================================================
// 
// ランキングUI処理[rankingUI.cpp]
// Author : Kajino Hiyori _Create2026/08/25
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "rankingUI.h"
#include "polygon2D.h"
#include "texture.h"
#include "manager.h"
#include "scene.h"
#include "ranking.h"
#include "game.h"
#include "result.h"
#include "debugproc.h"
#include "input.h"
#include "ranking_data.h"
#include "number2D.h"

//=============================
// マクロ定義
//=============================
#define RANKING_POS	(D3DXVECTOR3(SCREEN_CENTER.x, 75.0f, 0.0f))	// 題字位置
#define RANKING_RATE	(0.75f)	// 題字拡大率
#define RANKING_WIDTH	(350.0f * RANKING_RATE)	// 題字横幅
#define RANKING_HEIGHT	(50.0f * RANKING_RATE)		// 題字縦幅
#define RANK_POS		(D3DXVECTOR3(315.0f, 150.0f, 0.0f))	// 順位の表示位置
#define RANK_WIDTH		(250.0f)	// 順位の横幅
#define RANK_HEIGHT		(50.0f)		// 順位の縦幅

//=============================
// 静的メンバ変数宣言
//=============================
const char* CRankingUI::m_apFileName[CRankingUI::TYPE_MAX] =
{
	"data\\TEXTURE\\rankingUI\\ranking_txt000.png",	// RANKING
	"data\\TEXTURE\\rankingUI\\ranking_txt001.png",	// 1ST
	"data\\TEXTURE\\rankingUI\\ranking_txt002.png",	// 2ND
	"data\\TEXTURE\\rankingUI\\ranking_txt003.png",	// 3RD
	"data\\TEXTURE\\rankingUI\\ranking_txt004.png",	// 4TH
	"data\\TEXTURE\\rankingUI\\ranking_txt005.png",	// 5TH
	"data\\TEXTURE\\rankingUI\\ranking_txt006.png",	// YOURS
};

//=============================
// コンストラクタ
//=============================
CRankingUI::CRankingUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 中身のクリア
	memset(&m_apPolygon[0], NULL, sizeof m_apPolygon);	// ポリゴン情報
}

//=============================
// デストラクタ
//=============================
CRankingUI::~CRankingUI()
{

}

//=============================
// 生成処理
//=============================
CRankingUI* CRankingUI::Create(void)
{
	CRankingUI* pRankingUI = NULL;
	if (pRankingUI == NULL)
	{ // NULLが設定できている場合
		pRankingUI = new CRankingUI;
		if (pRankingUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pRankingUI->Init();

			// 種類設定
			pRankingUI->SetType(TYPE_TITLEUI);

			return pRankingUI;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CRankingUI::Init(void)
{
	// ポリゴンの用意
	m_apPolygon[TYPE_RANKING] = CPolygon2D::Create(RANKING_POS, RANKING_WIDTH, RANKING_HEIGHT, COLOR_WHITE);

	for (int nCntRanking = 0; nCntRanking < MAX_RANKING + 1; nCntRanking++)
	{
		m_apPolygon[nCntRanking + 1] = CPolygon2D::Create(D3DXVECTOR3(RANK_POS.x, RANK_POS.y + nCntRanking * (NUMBER_HEIGHT + RANING_HEIGHT), 0.0f), RANK_WIDTH, NUMBER_HEIGHT, COLOR_WHITE, CPolygon2D::LEFT_TOP);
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
	
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CRankingUI::Uninit(void)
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
void CRankingUI::Update(void)
{
	// シーンごとに処理を変更
	switch (CManager::GetMode())
	{
	case CScene::MODE_CREDIT:	// ランキング
		// ランキング処理
		UpdateRanking();
		break;

	default:
		break;
	}
}

//=============================
// 描画処理
//=============================
void CRankingUI::Draw(void)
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
// ランキングでの更新処理
//=============================
void CRankingUI::UpdateRanking(void)
{
	// 入力情報取得
	CInputKeyboard* pInpuutKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	CInputMouse* pMouse = CManager::GetInputMouse();

	// フェード情報
	CFade* pFade = CManager::GetFade();

	if (CManager::GetFadeState() == CFade::STATE_FADENONE)
	{
		// 遷移
		if ((pInpuutKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_START) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
			||pMouse->GetTrigger(CInputMouse::BUTTON_LEFT) == true)
		{
			pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_TITLE);
		}
	}
}