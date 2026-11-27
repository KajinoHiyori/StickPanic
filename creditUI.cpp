//========================================================
// 
// クレジットUI処理[creditUI.cpp]
// Author : Kajino Hiyori _Create2026/08/04
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "creditUI.h"
#include "object3D.h"
#include "texture.h"
#include "manager.h"
#include "scene.h"
#include "credit.h"
#include "game.h"
#include "result.h"
#include "debugproc.h"
#include "input.h"

//=============================
// マクロ定義
//=============================
#define LOGO_POS		(D3DXVECTOR3(0.0f, 10.0f, -150.0f))	// ロゴの位置
#define LOGO_ROT		(D3DXVECTOR3(-0.05f, 0.0f, 0.0f))	// ロゴの位置
#define LOGO_RATE		(0.7f)		// ロゴの拡大率
#define LOGO_WIDTH		(675.0f * LOGO_RATE)	// ロゴの幅
#define LOGO_HEIGHT		(338.0f * LOGO_RATE)	// ロゴの縦幅
#define SOUND_POS		(D3DXVECTOR3(-150.0f, 250.0f, 0.0f))		// BGMの位置
#define SOUND_ROT		(D3DXVECTOR3(-HALF_D3DXPI, -0.98f, 0.0f))	// BGMの角度
#define SOUND_RATE		(0.32f)	// BGMの拡大率
#define SOUND_WIDTH		(1200.f * SOUND_RATE)	// BGMの幅
#define SOUND_HEIGHT	(405.0f * SOUND_RATE)	// BGMの高さ
#define FONT_POS		(D3DXVECTOR3(300.0f, 250.0f, 50.0f))		// BGMの位置
#define FONT_ROT		(D3DXVECTOR3(-HALF_D3DXPI, 0.65f, 0.0f))	// BGMの角度
#define FONT_RATE		(0.5f)	// BGMの拡大率
#define FONT_WIDTH		(550.0f * FONT_RATE)	// BGMの幅
#define FONT_HEIGHT		(225.0f * FONT_RATE)	// BGMの高さ

//=============================
// 静的メンバ変数宣言
//=============================
const char* CCreditUI::m_apFileName[CCreditUI::TYPE_MAX] =
{
	"data\\TEXTURE\\creditUI\\credit_000.png",	// ロゴ
	"data\\TEXTURE\\creditUI\\credit_001.png",	// BGM/SE
	"data\\TEXTURE\\creditUI\\credit_002.png",	// 文字
};

//=============================
// コンストラクタ
//=============================
CCreditUI::CCreditUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 中身のクリア
	memset(&m_apPolygon[0], NULL, sizeof m_apPolygon);	// ポリゴン情報
}

//=============================
// デストラクタ
//=============================
CCreditUI::~CCreditUI()
{

}

//=============================
// 生成処理
//=============================
CCreditUI* CCreditUI::Create(void)
{
	CCreditUI* pCreditUI = NULL;
	if (pCreditUI == NULL)
	{ // NULLが設定できている場合
		pCreditUI = new CCreditUI;
		if (pCreditUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pCreditUI->Init();

			// 種類設定
			pCreditUI->SetType(TYPE_TITLEUI);

			return pCreditUI;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CCreditUI::Init(void)
{
	// ポリゴンの用意
	m_apPolygon[TYPE_LOGO] = CObject3D::Create(LOGO_POS, LOGO_ROT, COLOR_WHITE, LOGO_WIDTH, LOGO_HEIGHT);
	m_apPolygon[TYPE_SOUND] = CObject3D::Create(SOUND_POS, SOUND_ROT, COLOR_WHITE, SOUND_WIDTH, SOUND_HEIGHT);
	m_apPolygon[TYPE_FONT] = CObject3D::Create(FONT_POS, FONT_ROT, COLOR_WHITE, FONT_WIDTH, FONT_HEIGHT);
		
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
void CCreditUI::Uninit(void)
{
	
}

//=============================
// 更新処理
//=============================
void CCreditUI::Update(void)
{
	// シーンごとに処理を変更
	switch (CManager::GetMode())
	{
	case CScene::MODE_CREDIT:	// クレジット
		// クレジット処理
		UpdateCredit();
		break;

	default:
		break;
	}
}

//=============================
// 描画処理
//=============================
void CCreditUI::Draw(void)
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
// クレジットでの更新処理
//=============================
void CCreditUI::UpdateCredit(void)
{
}