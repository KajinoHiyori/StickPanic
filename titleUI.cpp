//========================================================
// 
// タイトルUI処理[titleUI.cpp]
// Author : Kajino Hiyori _Create2026/08/04
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "titleUI.h"
#include "polygon2D.h"
#include "texture.h"
#include "manager.h"
#include "scene.h"
#include "title.h"
#include "game.h"
#include "result.h"
#include "debugproc.h"
#include "input.h"
#include "quit.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================
#define LOGO_POS		(D3DXVECTOR3(640.0f, 150.0f, 0.0f))	// ロゴの位置
#define LOGO_RATE		(0.7f)		// ロゴの拡大率
#define LOGO_WIDTH		(369.0f * LOGO_RATE)	// ロゴの幅
#define LOGO_HEIGHT		(216.0f * LOGO_RATE)	// ロゴの縦幅
#define MENU_RATE		(0.4f)	// 選択メニューの拡大率
#define MENU_WIDTH		(522.0f * MENU_RATE)	// 選択メニューの幅
#define MENU_HEIGHT		(81.0f * MENU_RATE)	// 選択メニューの縦幅
#define GAMESTART_POS	(D3DXVECTOR3(240.0f, 350.0f, 0.0f))	// GAME STARTの位置
#define TUTORIAL_POS	(D3DXVECTOR3(GAMESTART_POS.x, 550.0f, 0.0f))	// TUTORIALの位置
#define RANKING_POS		(D3DXVECTOR3(1040.0f, GAMESTART_POS.y, 0.0f))	// RANKINGの位置
#define CREDITS_POS		(D3DXVECTOR3(RANKING_POS.x, TUTORIAL_POS.y, 0.0f))	// CREDITSの位置
#define QUITGAME_POS	(D3DXVECTOR3(640.0f, 650.0f, 0.0f))	// QUIT GAMEの位置
#define COLOR_SELECT	(D3DXCOLOR(1.0f, 1.0f, 0.0f, 1.0f))	// 選択時の色
#define COLOR_NONSELECT	(D3DXCOLOR(1.0f, 1.0f, 1.0f, 0.5f))	// 非選択時の色
#define FRAME			(3)	// モーション切り替え
#define VIBRATION		(3000)	// 振動強度
#define DECIDE_VIBTIME	(10)	// 選択時の振動時間
#define STICK_ROT		(D3DX_PI / 5.0f)	// スティックの選択値の基準

//=============================
// 静的メンバ変数宣言
//=============================
const char* CTitleUI::m_apFileName[CTitleUI::TYPE_MAX] =
{
	"data\\TEXTURE\\titleUI\\titleUI_000.png",	// ロゴ
	"data\\TEXTURE\\titleUI\\titleUI_001.png",	// GAME START
	"data\\TEXTURE\\titleUI\\titleUI_002.png",	// TUTORIAL
	"data\\TEXTURE\\titleUI\\titleUI_003.png",	// RANKING
	"data\\TEXTURE\\titleUI\\titleUI_004.png",	// CREDITS
	"data\\TEXTURE\\titleUI\\titleUI_005.png",	// QUIT GAME
};

//=============================
// コンストラクタ
//=============================
CTitleUI::CTitleUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 中身のクリア
	memset(&m_apPolygon[0], NULL, sizeof m_apPolygon);	// ポリゴン情報
	m_nSelect = TYPE_GAMESTART;
	m_bSelectMouse = false;
	m_bSwichMotion = true;
	m_mousePos = INIT_D3DVEC3;
	m_mousePosOld = INIT_D3DVEC3;
}

//=============================
// デストラクタ
//=============================
CTitleUI::~CTitleUI()
{

}

//=============================
// 生成処理
//=============================
CTitleUI* CTitleUI::Create(void)
{
	CTitleUI* pTitleUI = NULL;
	if (pTitleUI == NULL)
	{ // NULLが設定できている場合
		pTitleUI = new CTitleUI;
		if (pTitleUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pTitleUI->Init();

			// 種類設定
			pTitleUI->SetType(TYPE_TITLEUI);

			return pTitleUI;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CTitleUI::Init(void)
{
	// ポリゴンの用意
	m_apPolygon[TYPE_LOGO] = CPolygon2D::Create(LOGO_POS, LOGO_WIDTH, LOGO_HEIGHT, COLOR_WHITE);
	m_apPolygon[TYPE_GAMESTART] = CPolygon2D::Create(GAMESTART_POS, MENU_WIDTH, MENU_HEIGHT, COLOR_WHITE);
	m_apPolygon[TYPE_TUTORIAL] = CPolygon2D::Create(TUTORIAL_POS, MENU_WIDTH, MENU_HEIGHT, COLOR_WHITE);
	m_apPolygon[TYPE_RANKING] = CPolygon2D::Create(RANKING_POS, MENU_WIDTH, MENU_HEIGHT, COLOR_WHITE);
	m_apPolygon[TYPE_CREDITS] = CPolygon2D::Create(CREDITS_POS, MENU_WIDTH, MENU_HEIGHT, COLOR_WHITE);
	m_apPolygon[TYPE_QUITGAME] = CPolygon2D::Create(QUITGAME_POS, MENU_WIDTH, MENU_HEIGHT, COLOR_WHITE);
		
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
void CTitleUI::Uninit(void)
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
void CTitleUI::Update(void)
{
	// シーンごとに処理を変更
	switch (CManager::GetMode())
	{
	case CScene::MODE_TITLE:	// タイトル
		// タイトル処理
		UpdateTitle();
		break;

	default:
		break;
	}
}

//=============================
// 描画処理
//=============================
void CTitleUI::Draw(void)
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
// タイトルでの更新処理
//=============================
void CTitleUI::UpdateTitle(void)
{
	// QUIT情報
	CQuit* pQuit = static_cast<CTitle*>(CManager::GetScene())->GetQuit();

	if (pQuit->GetQuitState() == true)
	{ // QUIT中は処理を無視
		return;
	}

	// 選択処理[マウス以外]
	NormalSelecl();

	// 選択処理[マウス]
	MouseSelect();

	// 選択処理[スティック]
	StickSelect();

	// 色の更新
	for (int nCntSelect = TYPE_GAMESTART; nCntSelect <= TYPE_QUITGAME; nCntSelect++)
	{
		if (nCntSelect == m_nSelect)
		{
			m_apPolygon[nCntSelect]->SetColor(COLOR_SELECT);
		}
		else
		{
			m_apPolygon[nCntSelect]->SetColor(COLOR_NONSELECT);
		}
	}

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
			|| (m_bSelectMouse == true && pMouse->GetTrigger(CInputMouse::BUTTON_LEFT) == true))
		{
			switch (m_nSelect)
			{
			case TYPE_GAMESTART:	// ゲーム開始
				pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_GAME);
				CManager::GetSound()->Play(CSound::SE_ENTER);
				break;

			case TYPE_TUTORIAL:	// チュートリアル
				pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_TUTORIAL);
				CManager::GetSound()->Play(CSound::SE_ENTER);
				break;

			case TYPE_RANKING:	// ランキング
				pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_RANKING);
				CManager::GetSound()->Play(CSound::SE_ENTER);
				break;

			case TYPE_QUITGAME:	// ゲーム終了
				// アプリケーション終了
				pQuit->SetQuitState(true);
				CManager::GetSound()->Play(CSound::SE_ENTER);
				break;

			case TYPE_CREDITS:	// クレジット
				pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_CREDIT);
				CManager::GetSound()->Play(CSound::SE_ENTER);
				break;
			}
			int nLeft = pJoypad->GetVibrationLeft();
			int nRight = pJoypad->GetVibrationRight();
			nLeft += VIBRATION;
			nRight += VIBRATION;
			pJoypad->SetVibration(nLeft, nRight, DECIDE_VIBTIME);
		}
	}
}

//=============================
// マウスでの選択処理
//=============================
void CTitleUI::MouseSelect(void)
{
	bool bMouseSelect = false;
	// 入力情報取得
	CInputMouse* pMouse = CManager::GetInputMouse();
	
	// マウスの位置取得
	m_mousePosOld = m_mousePos;	// 過去の位置を格納
	m_mousePos = pMouse->GetClientPos();

	if (m_mousePos == m_mousePosOld)
	{ // マウスが動いていなければreturn
		CManager::GetDebugProc()->Print("stop\n");
		return;
	}

	// プレイヤー情報取得
	CLeftPlayer* pLeftPlayer = static_cast<CTitle*>(CManager::GetScene())->GetLeftPlayer();
	CRightPlayer* pRightPlayer = static_cast<CTitle*>(CManager::GetScene())->GetRightPlayer();
	m_bSelectMouse = false;
	int nSelectOld = m_nSelect;
	for (int nType = TYPE_GAMESTART; nType <= TYPE_QUITGAME; nType++)
	{
		if (m_mousePos.x >= m_apPolygon[nType]->GetPosition().x - MENU_WIDTH
			&& m_mousePos.x <= m_apPolygon[nType]->GetPosition().x + MENU_WIDTH	// 横幅の判定
			&& m_mousePos.y >= m_apPolygon[nType]->GetPosition().y - MENU_HEIGHT
			&& m_mousePos.y <= m_apPolygon[nType]->GetPosition().y + MENU_HEIGHT)	// 縦幅の判定
		{ // TYPE_GAMESTART
			m_nSelect = nType;
			bMouseSelect = true;
			
			if (m_bSwichMotion == true && nSelectOld != m_nSelect)
			{ // 過去に変更されていない
				switch (nType)
				{
				case TYPE_GAMESTART:	// GAME START
					pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_GAME, true, FRAME);
					pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_GAME, true, FRAME);
					break;

				case TYPE_TUTORIAL:	// TUTORIAL
					pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_TUTORIAL, true, FRAME);
					pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_TUTORIAL, true, FRAME);
					break;

				case TYPE_RANKING:	// RANKING
					pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_RANKING, true, FRAME);
					pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_RANKING, true, FRAME);
					break;

				case TYPE_CREDITS:	// CREDIT
					pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_CREDIT, true, FRAME);
					pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_CREDIT, true, FRAME);
					break;

				case TYPE_QUITGAME:	// QUIT GAME
					pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_BYE, true, FRAME);
					pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_BYE, true, FRAME);
					break;
				}
				CManager::GetSound()->Play(CSound::SE_SELECT);
			}
			m_bSwichMotion = false;
		}
	}
	m_bSelectMouse = bMouseSelect;

	if (bMouseSelect == false)
	{
		m_bSwichMotion = true;
	}
}

//=============================
// スティックでの選択処理
//=============================
void CTitleUI::StickSelect(void)
{
	// 入力情報
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	// プレイヤー情報取得
	CLeftPlayer* pLeftPlayer = static_cast<CTitle*>(CManager::GetScene())->GetLeftPlayer();
	CRightPlayer* pRightPlayer = static_cast<CTitle*>(CManager::GetScene())->GetRightPlayer();

	float fValueX, fValueY = 0.0f;
	int nSelect = 0;
	float fRot = 0.0f;

	if (pJoypad->GetLeftStickValue(&fValueX, &fValueY) == true)
	{
	}
	else if (pJoypad->GetRightStickValue(&fValueX, &fValueY) == true)
	{
	}
	else
	{ // 入力が行われていない場合は早期リターン
		return;
	}

	// 角度ごとにモード切り替え
	fRot = atan2f(fValueX, fValueY);
	if (fRot <= 0.0f && fRot > -STICK_ROT * 2.0f)
	{ // GAMESTART
		nSelect = TYPE_GAMESTART;
	}
	else if (fRot <= -STICK_ROT * 2.0f && fRot < STICK_ROT * 4.0f)
	{ // TUTORIAL
		nSelect = TYPE_TUTORIAL;
	}
	else if (fRot >= 0.0f && fRot < STICK_ROT * 2.0f)
	{ // RANKING
		nSelect = TYPE_RANKING;
	}
	else if (fRot >= STICK_ROT * 2.0f && fRot < STICK_ROT * 4.0f)
	{ // CREDIT
		nSelect = TYPE_CREDITS;
	}
	else
	{ // QUITGAME
		nSelect = TYPE_QUITGAME;
	}

	// 異なるモードを選んだ際にのみ処理を実行
	if (m_nSelect != nSelect)
	{
		switch (nSelect)
		{
		case TYPE_GAMESTART:	// GAMESTART
			m_nSelect = TYPE_GAMESTART;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_GAME, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_GAME, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
			break;

		case TYPE_TUTORIAL:	// TUTORIAL
			m_nSelect = TYPE_TUTORIAL;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_TUTORIAL, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_TUTORIAL, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
			break;

		case TYPE_RANKING:	// RANKING
			m_nSelect = TYPE_RANKING;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_RANKING, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_RANKING, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
			break;

		case TYPE_CREDITS:	// CREDIT
			m_nSelect = TYPE_CREDITS;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_CREDIT, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_CREDIT, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
			break;

		case TYPE_QUITGAME:	// QUITGAME
			m_nSelect = TYPE_QUITGAME;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_BYE, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_BYE, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
			break;
		}
	}
}

//=============================
// キーボード/パッド操作での
// 選択処理
//=============================
void CTitleUI::NormalSelecl(void)
{
	// 入力情報
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	
	// プレイヤー情報取得
	CLeftPlayer* pLeftPlayer = static_cast<CTitle*>(CManager::GetScene())->GetLeftPlayer();
	CRightPlayer* pRightPlayer = static_cast<CTitle*>(CManager::GetScene())->GetRightPlayer();

	switch (m_nSelect)
	{
	case TYPE_GAMESTART:	// GAME START
		if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_RIGHT) == true		// 右[joypad]
			|| pJoypad->GetRepeat(CInputJoypad::JOYKEY_LEFT) == true	// 左[joypad]
			|| pKeyboard->GetRepeat(DIK_D) == true || pKeyboard->GetRepeat(DIK_A) == true	// 左右[keyboard]
			|| pKeyboard->GetRepeat(DIK_RIGHTARROW) == true || pKeyboard->GetRepeat(DIK_LEFTARROW) == true)	// 左右[矢印キー]
		{ // 左右が押されたらRANKINGに変更
			m_nSelect = TYPE_RANKING;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_RANKING, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_RANKING, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		else if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_UP) == true	// 上[joypad]
			|| pKeyboard->GetRepeat(DIK_W) == true || pKeyboard->GetRepeat(DIK_UPARROW) == true)	// 上[keyboard]
		{ // 上が押されたらTYPE_QUITGAMEに変更
			m_nSelect = TYPE_QUITGAME;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_BYE, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_BYE, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		else if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_DOWN) == true	// 上[joypad]
			|| pKeyboard->GetRepeat(DIK_S) == true || pKeyboard->GetRepeat(DIK_DOWNARROW) == true)	// 上[keyboard]
		{ // 下が押されたらTYPE_TUTORIALに変更
			m_nSelect = TYPE_TUTORIAL;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_TUTORIAL, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_TUTORIAL, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		break;

	case TYPE_TUTORIAL:	// TUTORIAL
		if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_RIGHT) == true	// 右[joypad]
			|| pJoypad->GetRepeat(CInputJoypad::JOYKEY_LEFT) == true	// 左[joypad]
			|| pKeyboard->GetRepeat(DIK_D) == true || pKeyboard->GetRepeat(DIK_A) == true	// 左右[keyboard]
			|| pKeyboard->GetRepeat(DIK_RIGHTARROW) == true || pKeyboard->GetRepeat(DIK_LEFTARROW) == true)	// 左右[矢印キー]
		{ // 左右が押されたらTYPE_CREDITSに変更
			m_nSelect = TYPE_CREDITS;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_CREDIT, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_CREDIT, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		else if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_UP) == true	// 上[joypad]
			|| pKeyboard->GetRepeat(DIK_W) == true || pKeyboard->GetRepeat(DIK_UPARROW) == true)	// 上[keyboard]
		{ // 上が押されたらTYPE_GAMESTARTに変更
			m_nSelect = TYPE_GAMESTART;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_GAME, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_GAME, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		else if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_DOWN) == true	// 上[joypad]
			|| pKeyboard->GetRepeat(DIK_S) == true || pKeyboard->GetRepeat(DIK_DOWNARROW) == true)	// 上[keyboard]
		{ // 下が押されたらTYPE_QUITGAMEに変更
			m_nSelect = TYPE_QUITGAME;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_BYE, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_BYE, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		break;

	case TYPE_RANKING:	// RANKING
		if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_RIGHT) == true	// 右[joypad]
			|| pJoypad->GetRepeat(CInputJoypad::JOYKEY_LEFT) == true	// 左[joypad]
			|| pKeyboard->GetRepeat(DIK_D) == true || pKeyboard->GetRepeat(DIK_A) == true	// 左右[keyboard]
			|| pKeyboard->GetRepeat(DIK_RIGHTARROW) == true || pKeyboard->GetRepeat(DIK_LEFTARROW) == true)	// 左右[矢印キー]
		{ // 左右が押されたらGAME STARTに変更
			m_nSelect = TYPE_GAMESTART;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_GAME, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_GAME, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		else if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_UP) == true	// 上[joypad]
			|| pKeyboard->GetRepeat(DIK_W) == true || pKeyboard->GetRepeat(DIK_UPARROW) == true)	// 上[keyboard]
		{ // 上が押されたらTYPE_QUITGAMEに変更
			m_nSelect = TYPE_QUITGAME;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_BYE, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_BYE, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		else if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_DOWN) == true	// 上[joypad]
			|| pKeyboard->GetRepeat(DIK_S) == true || pKeyboard->GetRepeat(DIK_DOWNARROW) == true)	// 上[keyboard]
		{ // 下が押されたらTYPE_CREDITSに変更
			m_nSelect = TYPE_CREDITS;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_CREDIT, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_CREDIT, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		break;

	case TYPE_CREDITS:	// CREDIT
		if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_RIGHT) == true	// 右[joypad]
			|| pJoypad->GetRepeat(CInputJoypad::JOYKEY_LEFT) == true	// 左[joypad]
			|| pKeyboard->GetRepeat(DIK_D) == true || pKeyboard->GetRepeat(DIK_A) == true	// 左右[keyboard]
			|| pKeyboard->GetRepeat(DIK_RIGHTARROW) == true || pKeyboard->GetRepeat(DIK_LEFTARROW) == true)	// 左右[矢印キー]
		{ // 左右が押されたらTYPE_TUTORIALに変更
			m_nSelect = TYPE_TUTORIAL;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_TUTORIAL, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_TUTORIAL, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		else if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_UP) == true	// 上[joypad]
			|| pKeyboard->GetRepeat(DIK_W) == true || pKeyboard->GetRepeat(DIK_UPARROW) == true)	// 上[keyboard]
		{ // 上が押されたらTYPE_RANKINGに変更
			m_nSelect = TYPE_RANKING;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_RANKING, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_RANKING, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		else if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_DOWN) == true	// 下[joypad]
			|| pKeyboard->GetRepeat(DIK_S) == true || pKeyboard->GetRepeat(DIK_DOWNARROW) == true)	// 下[keyboard]
		{ // 下が押されたらTYPE_QUITGAMEに変更
			m_nSelect = TYPE_QUITGAME;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_BYE, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_BYE, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		break;

	case TYPE_QUITGAME:	// QUIT
		if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_LEFT) == true || pJoypad->GetRepeat(CInputJoypad::JOYKEY_UP) == true	// 左/上[joypad]
			|| pKeyboard->GetRepeat(DIK_A) == true || pKeyboard->GetRepeat(DIK_LEFTARROW) == true	// 左[keyboard]
			|| pKeyboard->GetRepeat(DIK_W) == true || pKeyboard->GetRepeat(DIK_UPARROW) == true)	// 上[keyboard]
		{ // 左/上が押されたらTYPE_TUTORIALに変更
			m_nSelect = TYPE_TUTORIAL;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_TUTORIAL, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_TUTORIAL, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		else if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_DOWN) == true	// 下[joypad]
			|| pKeyboard->GetRepeat(DIK_S) == true || pKeyboard->GetRepeat(DIK_DOWNARROW) == true)	// 下[keyboard]
		{ // 下が押されたらTYPE_GAMESTARTに変更
			m_nSelect = TYPE_GAMESTART;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_GAME, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_GAME, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		else if (pJoypad->GetRepeat(CInputJoypad::JOYKEY_RIGHT) == true	// 右[joybpad]
			|| pKeyboard->GetRepeat(DIK_D) == true || pKeyboard->GetRepeat(DIK_RIGHTARROW) == true)
		{ // 右が押されたらTYPE_CREDITSに変更
			m_nSelect = TYPE_CREDITS;
			pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_SELECT_CREDIT, true, FRAME);
			pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_SELECT_CREDIT, true, FRAME);
			CManager::GetSound()->Play(CSound::SE_SELECT);
		}
		break;
	}
}
