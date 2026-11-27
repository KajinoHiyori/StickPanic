//========================================================
// 
// ゲージ処理[lifeUI.cpp]
// Author : Kajino Hiyori _Create2026/07/21
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "lifeUI.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "polygon3D.h"
#include "number3D.h"
#include "pause.h"
#include "tutorial.h"
#include "game.h"
#include "scene.h"

//=============================
// マクロ定義
//=============================
#define NORMALIZE_POSX	(LIFEUI_WIDTH * 0.038f)	// inLifeUIの位置調整[X]
#define WIDTH	(30.0f)	// 幅
#define HEIGHT	(30.0f)	// 高さ
#define ADD_HEIGHT	(1.0f)	// 浮遊速度
#define DIS_ALPHA	(0.05f)	// 透明度変更値
#define SET_HEIGHT	(150.0f)	// 発生高度

//=============================
// 静的メンバ変数宣言
//=============================
const char* CLifeUI::m_apFileName[] =	// テクスチャ名
{
	"data\\TEXTURE\\calculation\\add.png",
	"data\\TEXTURE\\calculation\\dis.png",
	"data\\TEXTURE\\calculation\\mul.png",
	"data\\TEXTURE\\calculation\\div.png",
};

//=============================
// コンストラクタ
//=============================
CLifeUI::CLifeUI(CObject::PRIORITY priority) : CObject(priority)
{
	m_pos = INIT_D3DVEC3;	// 位置
	memset(&m_apNumber3D[0], 0, sizeof m_apNumber3D);	// 数値3D情報
	m_pPolygon3D = NULL;	// ポリゴン3D情報
	m_col = COLOR_WHITE;	// 体力増減表示色
}

//=============================
// デストラクタ
//=============================
CLifeUI::~CLifeUI()
{

}

//=============================
// ゲージ生成処理
//=============================
CLifeUI* CLifeUI::Create(D3DXVECTOR3 pos, D3DXCOLOR col, TYPE type, int nNum)
{
	CLifeUI* pLifeUI = NULL;
	if (pLifeUI == NULL)
	{
		pLifeUI = new CLifeUI;
		if (pLifeUI != NULL)
		{ // インスタンス生成に成功
			pLifeUI->Init(pos, col, type, nNum);
			return pLifeUI;
		}
	}
	return NULL;	// インスタンス生成に失敗
}

//=============================
// 初期化処理
//=============================
HRESULT CLifeUI::Init(D3DXVECTOR3 pos, D3DXCOLOR col, TYPE type, int nNum)
{
	// テクスチャ情報取得
	CTexture* pTexture = CManager::GetTexture();
	int nIdx = pTexture->Register(m_apFileName[(int)type]);

	// 値設定
	m_pos = pos;
	m_pos.y += SET_HEIGHT;
	m_col = col;

	// 四則演算子ポリゴンの用意
	m_pPolygon3D = CPolygon3D::Create(INIT_D3DVEC3, INIT_D3DVEC3, col, WIDTH, HEIGHT, CPolygon3D::LEFT_TOP);
	m_pPolygon3D->SetTextureIdx(nIdx);
	
	// 数字ポリゴンの用意[桁数に応じて変化]
	SetTecU(nNum);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CLifeUI::Uninit(void)
{
	if (m_pPolygon3D != NULL)
	{
		// 四則演算子の終了処理
		m_pPolygon3D->Uninit();
		m_pPolygon3D = NULL;
	}
	
	for (int nCntLifeUI = 0; nCntLifeUI < LIFEUI_DIGIT; nCntLifeUI++)
	{
		// ポリゴン3Dの終了処理
		if (m_apNumber3D[nCntLifeUI] != NULL)
		{
			m_apNumber3D[nCntLifeUI]->Uninit();
			m_apNumber3D[nCntLifeUI] = NULL;
		}
	}
}

//=============================
// 更新処理
//=============================
void CLifeUI::Update(void)
{
	// シーン情報取得
	switch (CManager::GetMode())
	{
	case CScene::MODE_TITLE:	// タイトル

		break;

	case CScene::MODE_TUTORIAL:	// チュートリアル
		
		break;

	case CScene::MODE_GAME:		// ゲーム
		if (static_cast<CGame*>(CManager::GetScene())->GetEneblePause() == true)
		{ // ポーズ中は早期リターン
			return;
		}
		break;

	case CScene::MODE_RESULT:	// リザルト

		break;

	case CScene::MODE_RANKING:	// ランキング

		break;
	}
	
	m_pos.y += ADD_HEIGHT;	// 高度変更
	m_col.a -= DIS_ALPHA;	// 透明度変更

	// 各ポリゴンに反映
	m_pPolygon3D->SetColor(m_col);
	for (int nCntLifeUI = 0; nCntLifeUI < LIFEUI_DIGIT; nCntLifeUI++)
	{ 
		if (m_apNumber3D[nCntLifeUI] != NULL)
		{
			m_apNumber3D[nCntLifeUI]->SetColor(m_col);
		}
	}

	if (m_col.a <= 0.0f)
	{ // 透明になった場合破棄
		Release();
	}
}

//=============================
//描画処理
//=============================
void CLifeUI::Draw(void)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// ライトをオフにする
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);

	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);	// 比較方法を設定(基準値より大きい場合描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)

	D3DXMATRIX mtxTrans;	// 計算用マトリックス
	D3DXMATRIX mtxView;		// ビューマトリックスの取得
	D3DXMATRIX mtxLifeUI;	// ゲージ用マトリックスの格納

	// 親となるマトリックスを設定
	D3DXMatrixIdentity(&m_mtxWorld);

	// ビューマトリックスを取得する
	pDevice->GetTransform(D3DTS_VIEW, &mtxView);

	// ポリゴンをカメラに対して正面に向ける
	D3DXMatrixInverse(&m_mtxWorld, NULL, &mtxView);	//逆行列を求める

	m_mtxWorld._41 = 0.0f;		//マトリックス(行列)の内容
	m_mtxWorld._42 = 0.0f;
	m_mtxWorld._43 = 0.0f;

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// UIのマトリックス情報を取得
	mtxLifeUI = m_mtxWorld;

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &mtxLifeUI);

	// 各ポリゴンの描画
	m_pPolygon3D->Draw(mtxLifeUI);
	for (int nCntLifeUI = 0; nCntLifeUI < LIFEUI_DIGIT; nCntLifeUI++)
	{
		if (m_apNumber3D[nCntLifeUI] != NULL)
		{
			m_apNumber3D[nCntLifeUI]->Draw(mtxLifeUI);
		}
	}

	// ライトをオンにする
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);

	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);	// 比較方法を設定(条件に関わらず描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)
}

//=============================
// 桁ごとの数値設定
//=============================
void CLifeUI::SetTecU(int nNum)
{
	// ローカルで数値保存
	int aTexU[LIFEUI_DIGIT] = {};
	
	for (int nCntTimer = 0; nCntTimer < LIFEUI_DIGIT; nCntTimer++)
	{
		if (nCntTimer == LIFEUI_DIGIT - 1)
		{
			aTexU[nCntTimer] = nNum % 10 / 1;
		}
		else
		{
			float fNumX = powf(static_cast <float>(10), static_cast <float>(LIFEUI_DIGIT - nCntTimer));		// 剰余算
			float fNumY = powf(static_cast <float>(10), static_cast <float>(LIFEUI_DIGIT - nCntTimer - 1));	// 除算
			aTexU[nCntTimer] = nNum % static_cast<int>(fNumX) / static_cast<int>(fNumY);
		}
	}

	if (aTexU[0] == 0)
	{ // 一桁の場合
		m_apNumber3D[0] = CNumber3D::Create(D3DXVECTOR3(WIDTH, 0.0f, 0.0f), m_col, WIDTH, HEIGHT, aTexU[1]);
		m_apNumber3D[1] = NULL;
	}
	else
	{ // 二桁以上の場合
		m_apNumber3D[0] = CNumber3D::Create(D3DXVECTOR3(WIDTH, 0.0f, 0.0f), m_col, WIDTH, HEIGHT, aTexU[0]);
		m_apNumber3D[1] = CNumber3D::Create(D3DXVECTOR3(WIDTH*2, 0.0f, 0.0f), m_col, WIDTH, HEIGHT, aTexU[1]);
	}
}
