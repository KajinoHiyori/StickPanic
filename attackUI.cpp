//========================================================
// 
// 攻撃UI処理[attackUI.cpp]
// Author : Kajino Hiyori _Create2026/09/03
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "tutorial.h"
#include "attackUI.h"
#include "texture.h"
#include "polygonField.h"
#include "manager.h"
#include "renderer.h"
#include "debugproc.h"
#include "input.h"
#include "sound.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "player_protocol.h"

//=============================
// マクロ定義
//=============================
#define RATE			(0.6f)	// 拡大率
#define FLICKER			(0.5f)	// ちらつき軽減
#define POS_Z			(50.0f)	// 位置補正
#define BG_WIDTH		(305.0f * RATE)	// 背景の幅
#define BG_DEPTH		(205.0f * RATE)	// 背景の奥行
#define ATTACK_WIDTH	(150.0f * RATE)	// 攻撃幅
#define ATTACK_DEPTH	(40.0f * RATE)	// 攻撃奥行

//=============================
// 静的メンバ変数宣言
//=============================
const char* CAttackUI::m_apFileName[TEXTURE_MAX] =	// 吹き出しのテクスチャ
{
	"data\\TEXTURE\\tutorialUI\\2D\\attack_bg.png",	// 背景
	"data\\TEXTURE\\tutorialUI\\2D\\Lshift.png",	// Lshift
	"data\\TEXTURE\\tutorialUI\\2D\\LBLT.png",		// LB/LT
	"data\\TEXTURE\\tutorialUI\\2D\\Rshift.png",	// Rshift
	"data\\TEXTURE\\tutorialUI\\2D\\RBRT.png",		// RB/RT
};

//=============================
// コンストラクタ
//=============================
CAttackUI::CAttackUI(CObject::PRIORITY priority) : CObject(priority)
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
CAttackUI::~CAttackUI()
{

}

//=============================
// 生成処理
//=============================
CAttackUI* CAttackUI::Create(TYPE type, D3DXVECTOR3 pos)
{
	CAttackUI* pAttackUI = NULL;
	if (pAttackUI == NULL)
	{ // NULLが設定できている場合
		pAttackUI = new CAttackUI;
		if (pAttackUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pAttackUI->Init(type, pos);

			// 種類設定
			pAttackUI->SetType(TYPE_TUTORIALUI);

			return pAttackUI;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CAttackUI::Init(TYPE type, D3DXVECTOR3 pos)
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
	m_apPolygon[TEXTYPE_SHITF] = CPolygonField::Create(D3DXVECTOR3(0.0f, FLICKER * 2.0f, POS_Z), INIT_D3DVEC3, COLOR_WHITE, ATTACK_WIDTH, ATTACK_DEPTH);
	m_apPolygon[TEXTYPE_TRIGGER] = CPolygonField::Create(D3DXVECTOR3(0.0f, FLICKER * 3.0f, -POS_Z), INIT_D3DVEC3, COLOR_WHITE, ATTACK_WIDTH, ATTACK_DEPTH);

	switch (m_type)
	{
	case TYPE_LEFT:	// 左
		m_apPolygon[TEXTYPE_SHITF]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_LSHIFT]));
		m_apPolygon[TEXTYPE_TRIGGER]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_LB]));
		m_col = COLOR_CYAN;
		break;

	case TYPE_RIGHT:	// 右
		m_apPolygon[TEXTYPE_SHITF]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_RSHIFT]));
		m_apPolygon[TEXTYPE_TRIGGER]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_RB]));
		m_col = COLOR_ORANGE;
		break;
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CAttackUI::Uninit(void)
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
void CAttackUI::Update(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	// 処理に応じて色を変更[keyboard]
	if ((m_type == TYPE_LEFT && pKeyboard->GetPress(DIK_LSHIFT) == true) || (m_type == TYPE_RIGHT && pKeyboard->GetPress(DIK_RSHIFT) == true))
	{
		m_apPolygon[TEXTYPE_SHITF]->SetColor(m_col);
	}
	else
	{
		m_apPolygon[TEXTYPE_SHITF]->SetColor(COLOR_WHITE);
	}

	// 処理に応じて色を変更[joypad]
	if ((m_type == TYPE_LEFT) && (pJoypad->GetPress(CInputJoypad::JOYKEY_LB) == true || pJoypad->GetPress(CInputJoypad::JOYKEY_LT) == true)
		|| (m_type == TYPE_RIGHT) && (pJoypad->GetPress(CInputJoypad::JOYKEY_RB) == true || pJoypad->GetPress(CInputJoypad::JOYKEY_RT) == true))
	{
		m_apPolygon[TEXTYPE_TRIGGER]->SetColor(m_col);
	}
	else
	{
		m_apPolygon[TEXTYPE_TRIGGER]->SetColor(COLOR_WHITE);
	}
}

//=============================
// 描画処理
//=============================
void CAttackUI::Draw(void)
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