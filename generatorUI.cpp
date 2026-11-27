//========================================================
// 
// 生成UI処理[generatorUI.h]
// Author : Kajino Hiyori _Create2026/07/09
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "manager.h"
#include "renderer.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "generatorUI.h"
#include "meshfield.h"
#include "color.h"
#include "debugproc.h"
#include "texture.h"

//=============================
// マクロ定義
//=============================
#define NUM_UI	(CGeneratorUI::TYPE_MAX)			// 生成UIの種類の最大数
#define WIDTH		(10.0f)						// 幅
#define DEPTH		(10.0f)						// 奥行
#define HEIGHT		(100.0f)						// 高さ
#define NORMAL		(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// 基本の法線
#define DEFAULT		(D3DXVECTOR3(0.0f, 0.0f, 0.0f))	// 基本の座標
#define MOVE		(1.5f)							// 移動量
#define ROTATE		(0.05f)							// 回転量
#define SIZE		(10.0f)							// 大きさ

//=============================
// 静的メンバ変数宣言
//=============================
const char* CGeneratorUI::m_apFilename[NUM_UI] =
{
	"data\\TEXTURE\\generator\\generator001.png",	// [TYPE_LIGHTNING]
	"data\\TEXTURE\\generator\\generator002.png",	// [TYPE_BOMB]
	"data\\TEXTURE\\generator\\generator003.png",	// [TYPE_RECOVER]
	"data\\TEXTURE\\generator\\generator004.png",	// [TYPE_STAR]
};
int CGeneratorUI::m_nNumAll = 0;	// 総数のクリア

//=============================
// コンストラクタ
//=============================
CGeneratorUI::CGeneratorUI(CObject::PRIORITY priority) : CObject3D(priority)
{
	m_type = TYPE_LIGHTNING;	// 生成UIの種類
	m_fWidth = 0.0f;		// 大きさ[幅]
	m_fDepth = 0.0f;		// 大きさ[奥行き]
	m_nIdxTexture = -1;		// テクスチャインデックス
	m_nNumAll++;			// 総数の加算
}

//=============================
// デストラクタ
//=============================
CGeneratorUI::~CGeneratorUI()
{

}

//=============================
// 生成UI生成処理
//=============================
CGeneratorUI* CGeneratorUI::Create(TYPE type, D3DXVECTOR3 pos, D3DXVECTOR3 rot, float fWidth, float fDepth)
{
	CGeneratorUI* pGeneratorUI = NULL;

	if (pGeneratorUI == NULL)
	{
		pGeneratorUI = new CGeneratorUI;	// インスタンス生成

		if (pGeneratorUI != NULL)
		{ // インスタンス生成に成功
			// エフェクトの初期化処理
			pGeneratorUI->Init(type, pos, rot, fWidth, fDepth);
			return pGeneratorUI;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CGeneratorUI::Init(TYPE type, D3DXVECTOR3 pos, D3DXVECTOR3 rot, float fWidth, float fDepth)
{
	// テクスチャの取得
	CTexture* pTexture = CManager::GetTexture();

	// テクスチャの読み込み
	int nIdx = pTexture->Register(m_apFilename[type]);

	// 3Dオブジェクトの初期化
	CObject3D::Init(pos, rot, COLOR_05fSHADOW, fWidth, fDepth);
	CObject3D::SetTextureIdx(nIdx);			// テクスチャ指定
	CObject3D::SetColor(COLOR_WHITE);	// 色指定

	// オブジェクトにタイプを指定
	CObject3D::SetType(TYPE_SHADOW);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CGeneratorUI::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// 3Dオブジェクトの終了処理
	CObject3D::Uninit();
}

//=============================
// 更新処理
//=============================
void CGeneratorUI::Update(void)
{

}

//=============================
// 描画処理
//=============================
void CGeneratorUI::Draw(void)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);

	// Object3Dの描画
	CObject3D::Draw();

	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);	// 比較方法を設定(条件に関わらず描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)
}

//=============================
// 位置更新処理
//=============================
void CGeneratorUI::SetPosition(D3DXVECTOR3 pos, D3DXVECTOR3 rot, CScene* pScene)
{
	// シーン情報
	CScene::MODE mode = CManager::GetMode();
	CMeshField* pMeshField = NULL;
	float fHeight = 0.0f;	// 高度格納
	D3DXVECTOR3 nor = INIT_D3DVEC3;	// メッシュの法線を格納

	// シーンごとに処理を分割
	switch (mode)
	{
	case CScene::MODE_TITLE:	// タイトル

		break;

	case CScene::MODE_TUTORIAL:	// チュートリアル
		pMeshField = static_cast<CTutorial*>(CManager::GetScene())->GetMeshField();
		break;

	case CScene::MODE_GAME:		// ゲーム
		pMeshField = static_cast<CGame*>(CManager::GetScene())->GetMeshField();
		break;

	case CScene::MODE_RESULT:	// リザルト

		break;
	}

	if (pMeshField != NULL)
	{
		fHeight = pMeshField->GetHeight(pos, &nor);	// 高度取得
		// 角度の変更
		rot.x = atan2f(-nor.z, -nor.y);
		rot.y = 0.0f;
		rot.z = atan2f(-nor.x, -nor.y);
	}

	// 位置更新
	pos.y = fHeight;
	CObject3D::SetPosition(pos);
	CObject3D::SetRotation(rot);
}

//=============================
// テクスチャ設定処理
//=============================
void CGeneratorUI::SetType(TYPE type)
{
	// テクスチャの取得
	CTexture* pTexture = CManager::GetTexture();

	// テクスチャの読み込み
	int nIdx = pTexture->Register(m_apFilename[type]);

	// 3Dオブジェクトの初期化
	CObject3D::SetTextureIdx(nIdx);			// テクスチャ指定
}