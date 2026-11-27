//========================================================
// 
// 移動UI処理[moveUI.cpp]
// Author : Kajino Hiyori _Create2026/09/03
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "tutorial.h"
#include "moveUI.h"
#include "texture.h"
#include "polygonField.h"
#include "manager.h"
#include "renderer.h"
#include "debugproc.h"
#include "input.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================
#define RATE		(0.6f)	// 拡大率
#define FLICKER		(0.5f)	// ちらつき軽減
#define BG_WIDTH	(300.0f * RATE)	// 背景の幅
#define BG_DEPTH	(BG_WIDTH)	// 背景の奥行
#define STICK_WIDTH	(100.0f * RATE)	// スティック幅
#define STICK_DEPTH	(STICK_WIDTH)	// スティック奥行
#define KEY_POS		(200.0f * RATE)	// キーの位置
#define KEY_WIDTH	(60.0f * RATE)		// キーの幅
#define KEY_DEPTH	(KEY_WIDTH)		// キーの奥行
#define STICK_DISTANCE	(10.0f)		// スティック移動量

//=============================
// 静的メンバ変数宣言
//=============================
const char* CMoveUI::m_apFileName[TEXTURE_MAX] =	// 吹き出しのテクスチャ
{
	"data\\TEXTURE\\tutorialUI\\2D\\move_bg.png",	// 背景
	"data\\TEXTURE\\tutorialUI\\2D\\stick_LBG.png",	// Lスティック背景
	"data\\TEXTURE\\tutorialUI\\2D\\stick_L.png",	// Lスティック
	"data\\TEXTURE\\tutorialUI\\2D\\stick_RBG.png",	// Rスティック背景
	"data\\TEXTURE\\tutorialUI\\2D\\stick_R.png",	// Rスティック
	"data\\TEXTURE\\tutorialUI\\2D\\key_W.png",	// W
	"data\\TEXTURE\\tutorialUI\\2D\\key_A.png",	// A
	"data\\TEXTURE\\tutorialUI\\2D\\key_S.png",	// S
	"data\\TEXTURE\\tutorialUI\\2D\\key_D.png",	// D
	"data\\TEXTURE\\tutorialUI\\2D\\key_I.png",	// I
	"data\\TEXTURE\\tutorialUI\\2D\\key_J.png",	// J
	"data\\TEXTURE\\tutorialUI\\2D\\key_K.png",	// K
	"data\\TEXTURE\\tutorialUI\\2D\\key_L.png",	// L
};

//=============================
// コンストラクタ
//=============================
CMoveUI::CMoveUI(CObject::PRIORITY priority) : CObject(priority)
{
	for (int nPolygon = 0; nPolygon < TEXTYPE_MAX; nPolygon++)
	{
		m_apPolygon[nPolygon] = NULL;	// ポリゴン情報
	}
	m_Pos = INIT_D3DVEC3;		// 位置情報
	m_Rot = INIT_D3DVEC3;		// 向き情報
	m_col = COLOR_WHITE;		// 色情報
	m_type = TYPE_NONE;
}

//=============================
// デストラクタ
//=============================
CMoveUI::~CMoveUI()
{

}

//=============================
// 生成処理
//=============================
CMoveUI* CMoveUI::Create(TYPE type, D3DXVECTOR3 pos)
{
	CMoveUI* pMoveUI = NULL;
	if (pMoveUI == NULL)
	{ // NULLが設定できている場合
		pMoveUI = new CMoveUI;
		if (pMoveUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pMoveUI->Init(type, pos);

			// 種類設定
			pMoveUI->SetType(TYPE_TUTORIALUI);

			return pMoveUI;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CMoveUI::Init(TYPE type, D3DXVECTOR3 pos)
{
	// 自身の種類を設定
	m_type = type;
	m_Pos = pos;
	SetPosition(pos);

	// テクスチャ情報取得
	CTexture* pTexture = CManager::GetTexture();

	// ポリゴンの用意
	//m_apPolygon[TEXTYPE_BG] = CPolygonField::Create(D3DXVECTOR3(0.0f, FLICKER, 0.0f), INIT_D3DVEC3, COLOR_WHITE, BG_WIDTH, BG_DEPTH);
	//m_apPolygon[TEXTYPE_BG]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_BG]));
	m_apPolygon[TEXTYPE_STICKBG] = CPolygonField::Create(D3DXVECTOR3(0.0f, FLICKER * 2.0f, 0.0f), INIT_D3DVEC3, COLOR_WHITE, STICK_WIDTH, STICK_DEPTH);
	m_apPolygon[TEXTYPE_STICK] = CPolygonField::Create(D3DXVECTOR3(0.0f, FLICKER * 3.0f, 0.0f), INIT_D3DVEC3, COLOR_WHITE, STICK_WIDTH, STICK_DEPTH);
	m_apPolygon[TEXTYPE_UP] = CPolygonField::Create(D3DXVECTOR3(0.0f, FLICKER * 4.0f, KEY_POS), INIT_D3DVEC3, COLOR_WHITE, KEY_WIDTH, KEY_DEPTH);
	m_apPolygon[TEXTYPE_DOWN] = CPolygonField::Create(D3DXVECTOR3(0.0f, FLICKER * 4.0f, -KEY_POS), INIT_D3DVEC3, COLOR_WHITE, KEY_WIDTH, KEY_DEPTH);
	m_apPolygon[TEXTYPE_LEFT] = CPolygonField::Create(D3DXVECTOR3(-KEY_POS, FLICKER * 4.0f, 0.0f), INIT_D3DVEC3, COLOR_WHITE, KEY_WIDTH, KEY_DEPTH);
	m_apPolygon[TEXTYPE_RIGHT] = CPolygonField::Create(D3DXVECTOR3(KEY_POS, FLICKER * 4.0f, 0.0f), INIT_D3DVEC3, COLOR_WHITE, KEY_WIDTH, KEY_DEPTH);

	switch (m_type)
	{
	case TYPE_LEFT:	// 左
		// スティック情報
		m_apPolygon[TEXTYPE_STICKBG]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_LSTICKBG]));
		m_apPolygon[TEXTYPE_STICK]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_LSTICK]));

		// キー情報
		m_apPolygon[TEXTYPE_UP]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_W]));
		m_apPolygon[TEXTYPE_DOWN]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_S]));
		m_apPolygon[TEXTYPE_LEFT]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_A]));
		m_apPolygon[TEXTYPE_RIGHT]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_D]));
		m_col = COLOR_CYAN;
		break;

	case TYPE_RIGHT:	// 右
		// スティック情報
		m_apPolygon[TEXTYPE_STICKBG]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_RSTICKBG]));
		m_apPolygon[TEXTYPE_STICK]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_RSTICK]));

		// キー情報
		m_apPolygon[TEXTYPE_UP]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_I]));
		m_apPolygon[TEXTYPE_DOWN]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_K]));
		m_apPolygon[TEXTYPE_LEFT]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_J]));
		m_apPolygon[TEXTYPE_RIGHT]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_L]));
		m_col = COLOR_ORANGE;
		break;
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CMoveUI::Uninit(void)
{
	for (int nPolygon = 0; nPolygon < TEXTYPE_MAX; nPolygon++)
	{
		if (m_apPolygon[nPolygon] != NULL)
		{ // ポリゴンの破棄
			m_apPolygon[nPolygon]->Uninit();
			m_apPolygon[nPolygon] = NULL;
		}
	}
}

//=============================
// 更新処理
//=============================
void CMoveUI::Update(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	// 処理に応じて色を変更[keyboard]
	if ((m_type == TYPE_LEFT && pKeyboard->GetPress(DIK_W) == true) || (m_type == TYPE_RIGHT && pKeyboard->GetPress(DIK_I) == true))
	{ // 上
		m_apPolygon[TEXTYPE_UP]->SetColor(m_col);
	}
	else
	{
		m_apPolygon[TEXTYPE_UP]->SetColor(COLOR_WHITE);
	}
	if ((m_type == TYPE_LEFT && pKeyboard->GetPress(DIK_S) == true) || (m_type == TYPE_RIGHT && pKeyboard->GetPress(DIK_K) == true))
	{ // 下
		m_apPolygon[TEXTYPE_DOWN]->SetColor(m_col);
	}
	else
	{
		m_apPolygon[TEXTYPE_DOWN]->SetColor(COLOR_WHITE);
	}
	if ((m_type == TYPE_LEFT && pKeyboard->GetPress(DIK_A) == true) || (m_type == TYPE_RIGHT && pKeyboard->GetPress(DIK_J) == true))
	{ // 左
		m_apPolygon[TEXTYPE_LEFT]->SetColor(m_col);
	}
	else
	{
		m_apPolygon[TEXTYPE_LEFT]->SetColor(COLOR_WHITE);
	}
	if ((m_type == TYPE_LEFT && pKeyboard->GetPress(DIK_D) == true) || (m_type == TYPE_RIGHT && pKeyboard->GetPress(DIK_L) == true))
	{ // 右
		m_apPolygon[TEXTYPE_RIGHT]->SetColor(m_col);
	}
	else
	{
		m_apPolygon[TEXTYPE_RIGHT]->SetColor(COLOR_WHITE);
	}

	// 処理に応じて色を変更[joypad]
	// スティック処理
	float valueH = 0.0f;
	float valueV = 0.0f;
	if ((m_type == TYPE_LEFT && pJoypad->GetLeftStickValue(&valueH, &valueV) == true) || (m_type == TYPE_RIGHT && pJoypad->GetRightStickValue(&valueH, &valueV) == true))
	{
		float fAngle = atan2f(-valueH, -valueV);
		fAngle = AngleNormalize(-fAngle);
		m_apPolygon[TEXTYPE_STICK]->SetPosition(D3DXVECTOR3(sinf(fAngle) * STICK_DISTANCE, FLICKER * 3.0f, cosf(fAngle) * -STICK_DISTANCE));
		m_apPolygon[TEXTYPE_STICK]->SetColor(m_col);
	}
	else
	{
		m_apPolygon[TEXTYPE_STICK]->SetPosition(D3DXVECTOR3(0.0f, FLICKER * 3.0f, 0.0f));
		m_apPolygon[TEXTYPE_STICK]->SetColor(COLOR_WHITE);
	}
	
}

//=============================
// 描画処理
//=============================
void CMoveUI::Draw(void)
{
	LPDIRECT3DDEVICE9 pDevice = CManager::GetRenderer()->GetDevice();	// デバイスの取得
	
	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);	// 比較方法を設定(基準値より大きい場合描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)

	// ライトをオフにする
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	
	D3DXMATRIX mtxTrans, mtxRot;	// 計算用マトリックス
	D3DXMATRIX mtxView;		// ビューマトリックスの取得
	D3DXMATRIX mtxSet;		//設定用マトリックスの格納

	// 親となるマトリックスを設定
	D3DXMatrixIdentity(&mtxSet);

	// ビューマトリックスを取得する
	pDevice->GetTransform(D3DTS_VIEW, &mtxView);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_Rot.y, m_Rot.x, m_Rot.z);
	D3DXMatrixMultiply(&mtxSet, &mtxSet, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_Pos.x, m_Pos.y, m_Pos.z);
	D3DXMatrixMultiply(&mtxSet, &mtxSet, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &mtxSet);

	// ポリゴンの描画
	for (int nPolygon = 0; nPolygon < TEXTYPE_MAX; nPolygon++)
	{
		if (m_apPolygon[nPolygon] == NULL)
		{
			continue;
		}	// 矢印の描画
		m_apPolygon[nPolygon]->Draw(mtxSet);
	}

	// ライトをオンにする
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);

	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);	// 比較方法を設定(条件に関わらず描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)
}