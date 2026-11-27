//========================================================
// 
// チュートリアルUI処理[tutorialUI.cpp]
// Author : Kajino Hiyori _Create2026/08/04
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "tutorial.h"
#include "tutorialUI.h"
#include "texture.h"
#include "polygon3D.h"
#include "polygon2D.h"
#include "objectBillboardAnim.h"
#include "object3D.h"
#include "manager.h"
#include "renderer.h"
#include "input.h"
#include "sound.h"
#include "debugproc.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "triangle.h"
#include "camera.h"
#include "fade.h"
#include "enemy.h"
#include "enemy_running.h"
#include "particle.h"
#include "modeselectUI.h"
#include "moveUI.h"
#include "attackUI.h"

//=============================
// マクロ定義
//=============================
#define BALLOON_L_POS			(D3DXVECTOR3(-125.0f, 200.0f, 0.0f))	// L吹き出しの位置
#define BALLOON_R_POS			(D3DXVECTOR3(-BALLOON_L_POS.x, BALLOON_L_POS.y, 0.0f))		// R吹き出しの位置
#define BALLOON_RATE			(0.2f)		// 吹き出しの拡大率
#define BALLOON_WIDTH			(1000.0f * BALLOON_RATE)	// 吹き出しの幅
#define BALLOON_HEIGHT			(300.0f * BALLOON_RATE)	// 吹き出しの高さ
#define NEXT_BALLOON			(300)	// 次の吹き出しに移るまでの間隔を設定
#define NEXT_OK					(120)	// OKから次の吹き出しに移るまでの間隔
#define NEXT_ANIME				(900)	// アニメーションからの切り替え
#define SET_BALLOON				(10)	// 吹き出しを設定する間隔
#define CYANINDUCTION_POS		(D3DXVECTOR3(-450.0f, 0.0f, 1000.0f))	// 水色の誘導エリア位置
#define ORANGEINDUCTION_POS		(D3DXVECTOR3(-CYANINDUCTION_POS.x, 0.0f, CYANINDUCTION_POS.z))	// オレンジの誘導エリア位置
#define YELLOWINDUCTION_POS		(D3DXVECTOR3(0.0f, 0.0f, 2000.0f))	// オレンジの誘導エリア位置
#define SOLOINDUCTION_RADIUS	(100.0f)	// 1体用の半径
#define PAIRINDUCTION_RADIUS	(450.0f)	// 2体用の半径
#define INDUCTION_HEIGHT		(50.0f)		// 誘導エリア高度
#define NEXT_COLORCHANGE		(2 * 2)		// 色切り替えによる遷移
#define NEXT_MOVEINPUT			(250)		// 移動時間による遷移
#define ARROW_POS				(D3DXVECTOR3(0.0f, 10.0f, 50.0f))	// 矢印の位置
#define ARROW_ROT				(D3DXVECTOR3(0.0f, 0.0f, 0.0f))	// 矢印の向き
#define ARROW_RATE				(0.8f)		// 矢印の拡大率
#define ARROW_WIDTH				(75.0f * ARROW_RATE)		// 矢印の幅
#define ARROW_HEIGHT			(350.0f * ARROW_RATE)	// 矢印の縦幅
#define ENEMY_AREA_CEMTER		(D3DXVECTOR3(0.0f, 0.0f, -1000.0f))	// 敵を倒すエリアの中心位置
#define GREENENEMY_POS			(D3DXVECTOR3(-200.0f, 950.0f, ENEMY_AREA_CEMTER.z))				// 緑の敵生成位置
#define VIOLETENEMY_POS			(D3DXVECTOR3(-GREENENEMY_POS.x, GREENENEMY_POS.y, ENEMY_AREA_CEMTER.z))	// 紫の敵生成位置
#define PARTICLE_LIFE			(30)	// パーティクル継続時間
#define MODESELECT_GAME			(D3DXVECTOR3(-2000.0f, 1.0f, 2000.0f))	// モード選択[ゲーム]位置
#define MODESELECT_TITLE		(D3DXVECTOR3(-MODESELECT_GAME.x, 1.0f, MODESELECT_GAME.z))	// モード選択[タイトル]位置
#define TITLE_POS				(D3DXVECTOR3(5.0f, 5.0f, 0.0f))	// RETURN TITLEの位置
#define TITLE_RATE				(0.5f)			// RETURN TITLEの拡大率
#define TITLE_WIDTH				(360.0f * TITLE_RATE)		// RETURN TITLEの横幅
#define TITLE_HEIGHT			(180.0f * TITLE_RATE)		// RETURN TITLEの縦幅
#define ALPHA_CHANGE			(0.005f)		// RETURN TITLEのアルファ値変更幅
#define FRAME					(10)	// playerのモーション切り替え
#define ANIME_WIDTH				(135.0f)	// アニメーションポリゴン幅
#define ANIME_HEIGHT			(111.0f)	// アニメーションポリゴン高さ
#define ANIME_POSY				(400.0f)	// 高度正規化
#define ANIME_FRAME				(10)		// アニメーション再生間隔
#define ANIME_MAX				(6)			// アニメーション総数
#define TEX_WIDTH				(1.0f / (float)ANIME_MAX)	// テクスチャ幅
#define TEX_HEIGHT				(1.0f)		// テクスチャ高さ
#define MOVEUI_DISTANCE			(250.0f)	// 移動UI位置

//=============================
// 静的メンバ変数宣言
//=============================
const char* CTutorialUI::m_apSpeechBalloon[BALLOON_MAX] =	// 吹き出しのテクスチャ
{
	"data\\TEXTURE\\tutorialUI\\3D\\balloon000.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon001.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon002.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon003.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon004.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon005.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon006.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon007.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon008.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon009.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon010.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon011.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon012.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon013.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon014.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon015.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon016.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon017.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon018.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon019.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon020.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon021.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon022.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon023.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon024.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon025.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon026.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon027.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon028_01.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon028_02.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon029.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon030.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon031.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon032.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon033.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon034.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon035.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon036.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloon037.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloonOK_L.png",
	"data\\TEXTURE\\tutorialUI\\3D\\balloonOK_R.png",
};

const char* CTutorialUI::m_apFileName[TYPE_MAX] =	// テクスチャ名
{
	"data\\TEXTURE\\tutorialUI\\3D\\arrow_L.png",
	"data\\TEXTURE\\tutorialUI\\3D\\arrow_R.png",
	"data\\TEXTURE\\tutorialUI\\2D\\return_title.png",
	"data\\TEXTURE\\tutorialUI\\3D\\manga000.png",
	"data\\TEXTURE\\tutorialUI\\3D\\manga001.png",
};

//=============================
// コンストラクタ
//=============================
CTutorialUI::CTutorialUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_phase = PHASE_START;	// 現在の状況
	m_state = STATE_STOP;	// 操作状態
	m_nPhaseCounter = 0;	// フェーズ遷移管理
	for (int nCntPlayer = 0; nCntPlayer < NUM_PLAYABLEPLAYER; nCntPlayer++)
	{
		m_apInduction[nCntPlayer] = NULL;	// 誘導エリアの用意
		m_apArrow[nCntPlayer] = NULL;		// 矢印情報
		m_rotArrow[nCntPlayer] = D3DXVECTOR3(-HALF_D3DXPI, 0.0f, 0.0f);	// 矢印方向情報
		m_apBalloon[nCntPlayer] = NULL;	// 吹き出し情報
		m_apAnime[nCntPlayer] = NULL;
		m_aPosPlayers[nCntPlayer] = INIT_D3DVEC3;
		m_aSetCounter[nCntPlayer] = 0;
		m_aBalloonNext[nCntPlayer] = BALLOON_000;
		m_aBalloonState[nCntPlayer] = BALLOONSTATE_NOTDISP;
		m_abEnableSet[nCntPlayer] = true;
		m_abSetOK[nCntPlayer] = false;
	}
	m_bSort = false;	// 描画順切り替え
	m_areaInOld = CInduction::AREAIN_NONE;
	m_nChangeCounter = 0;
	m_pGreenEnemy = NULL;
	m_pVioletEnemy = NULL;
	m_pStartGame = NULL;
	m_pLeftMove = NULL;
	m_pRightMove = NULL;
	m_pLeftAttack = NULL;
	m_pRightAttack = NULL;
	m_pReturnTitle = NULL;
	m_pTitleInfo = NULL;
	m_bAlpha = false;
}

//=============================
// デストラクタ
//=============================
CTutorialUI::~CTutorialUI()
{

}

//=============================
// 生成処理
//=============================
CTutorialUI* CTutorialUI::Create(void)
{
	CTutorialUI* pTutorialUI = NULL;
	if (pTutorialUI == NULL)
	{ // NULLが設定できている場合
		pTutorialUI = new CTutorialUI;
		if (pTutorialUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pTutorialUI->Init();

			// 種類設定
			pTutorialUI->SetType(TYPE_TUTORIALUI);

			return pTutorialUI;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CTutorialUI::Init(void)
{
	// ポリゴンの用意
	m_apBalloon[0] = CPolygon3D::Create(BALLOON_L_POS, INIT_D3DVEC3, COLOR_WHITE, BALLOON_WIDTH, 0.0f);
	m_apBalloon[1] = CPolygon3D::Create(BALLOON_R_POS, INIT_D3DVEC3, COLOR_WHITE, BALLOON_WIDTH, 0.0f);

	for (int nCntBalloon = 0; nCntBalloon < NUM_PLAYABLEPLAYER; nCntBalloon++)
	{
		if (m_apBalloon[nCntBalloon] != NULL)
		{ // 使用されている場合
			m_apBalloon[nCntBalloon]->SetTextureIdx(CManager::GetTexture()->Register(m_apSpeechBalloon[nCntBalloon]));
		}
	}

	// タイトルに戻る案内用のポリゴンを用意
	m_pTitleInfo = CPolygon2D::Create(TITLE_POS, TITLE_WIDTH, TITLE_HEIGHT, COLOR_WHITE, CPolygon2D::LEFT_TOP);
	m_pTitleInfo->SetTextureIdx(CManager::GetTexture()->Register(m_apFileName[TYPE_RETURN]));
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CTutorialUI::Uninit(void)
{
	for (int nCntPlayer = 0; nCntPlayer < NUM_PLAYABLEPLAYER; nCntPlayer++)
	{
		if (m_apBalloon[nCntPlayer] != NULL)
		{ // 吹き出しの破棄
			m_apBalloon[nCntPlayer]->Uninit();
			m_apBalloon[nCntPlayer] = NULL;
		}

		if (m_apArrow[nCntPlayer] != NULL)
		{ // 矢印の破棄
			m_apArrow[nCntPlayer]->Uninit();
			m_apArrow[nCntPlayer] = NULL;
		}

		if (m_apAnime[nCntPlayer] != NULL)
		{ // アニメーションポリゴン破棄
			m_apAnime[nCntPlayer] = NULL;
		}

		if (m_apInduction[nCntPlayer] != NULL)
		{ // 説明の破棄
			m_apInduction[nCntPlayer] = NULL;
		}
	}

	if (m_pTitleInfo != NULL)
	{ // タイトルに戻る案内用のポリゴン破棄
		m_pTitleInfo->Uninit();
		m_pTitleInfo = NULL;
	}

	m_pReturnTitle = NULL;
	m_pStartGame = NULL;
}

//=============================
// 更新処理
//=============================
void CTutorialUI::Update(void)
{
	// 位置取得
	D3DXVECTOR3 aPos[NUM_PLAYABLEPLAYER];
	aPos[0] = static_cast<CTutorial*>(CManager::GetScene())->GetLeftPlayer()->GetPosition();
	aPos[1] = static_cast<CTutorial*>(CManager::GetScene())->GetRightPlayer()->GetPosition();

	// 位置設定
	for (int nCntBalloon = 0; nCntBalloon < NUM_PLAYABLEPLAYER; nCntBalloon++)
	{
		m_aPosPlayers[nCntBalloon] = aPos[nCntBalloon];
	}

	// フェーズごとの処理を変化
	switch (m_phase)
	{
	case PHASE_START:	// 開始
		UpdateStart();
		break;

	case PHASE_MOVE:	// 移動
		UpdateMove();
		break;

	case PHASE_COLORCHANGE:	// 色変更
		UpdateColorChange();
		break;

	case PHASE_COLORINFO:	// 色説明
		UpdateColotInfo();
		break;

	case PHASE_ATTACK:	// 攻撃
		UpdateAttack();
		break;

	case PHASE_DAMAGE:	// 被弾
		UpdateDamage();
		break;
	}

	// 吹き出しの更新処理
	UpdateBalloon();

	// タイトルに戻る案内の更新処理
	UpdateTitleInfo();

	CManager::GetDebugProc()->Print("phase : %d\n", m_phase);
}

//=============================
// 描画処理
//=============================
void CTutorialUI::Draw(void)
{
	LPDIRECT3DDEVICE9 pDevice = CManager::GetRenderer()->GetDevice();	// デバイスの取得
	
	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);	// 比較方法を設定(基準値より大きい場合描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)

	// ライトをオフにする
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);

	// 矢印の描画
	for (int nCntArrow = 0; nCntArrow < NUM_PLAYABLEPLAYER; nCntArrow++)
	{
		// 吹き出しの描画
		if (m_apArrow[nCntArrow] == NULL)
		{
			continue;
		}
		D3DXMATRIX mtxTrans, mtxRot;	// 計算用マトリックス
		D3DXMATRIX mtxView;		// ビューマトリックスの取得
		D3DXMATRIX mtxSet;		//設定用マトリックスの格納

		// 親となるマトリックスを設定
		D3DXMatrixIdentity(&mtxSet);

		// ビューマトリックスを取得する
		pDevice->GetTransform(D3DTS_VIEW, &mtxView);

		// 向きを反映
		D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rotArrow[nCntArrow].y, m_rotArrow[nCntArrow].x, m_rotArrow[nCntArrow].z);
		D3DXMatrixMultiply(&mtxSet, &mtxSet, &mtxRot);

		// 位置を反映
		D3DXMatrixTranslation(&mtxTrans, m_aPosPlayers[nCntArrow].x, m_aPosPlayers[nCntArrow].y, m_aPosPlayers[nCntArrow].z);
		D3DXMatrixMultiply(&mtxSet, &mtxSet, &mtxTrans);

		// ワールドマトリックスの設定
		pDevice->SetTransform(D3DTS_WORLD, &mtxSet);

		// 矢印の描画
		m_apArrow[nCntArrow]->Draw(mtxSet);
	}

	// 吹き出しの描画
	if (m_bSort == false)
	{ // Lが奥にいる
		for (int nCntBalloon = 0; nCntBalloon < NUM_PLAYABLEPLAYER; nCntBalloon++)
		{
			D3DXMATRIX mtxTrans;	// 計算用マトリックス
			D3DXMATRIX mtxView;		// ビューマトリックスの取得
			D3DXMATRIX mtxHoming;	// ホーミング用マトリックスの格納

			// 親となるマトリックスを設定
			D3DXMatrixIdentity(&m_mtxBalloon[nCntBalloon]);

			// ビューマトリックスを取得する
			pDevice->GetTransform(D3DTS_VIEW, &mtxView);

			// ポリゴンをカメラに対して正面に向ける
			D3DXMatrixInverse(&m_mtxBalloon[nCntBalloon], NULL, &mtxView);	//逆行列を求める

			m_mtxBalloon[nCntBalloon]._41 = 0.0f;		//マトリックス(行列)の内容
			m_mtxBalloon[nCntBalloon]._42 = 0.0f;
			m_mtxBalloon[nCntBalloon]._43 = 0.0f;

			// 位置を反映
			D3DXMatrixTranslation(&mtxTrans, m_aPosPlayers[nCntBalloon].x, m_aPosPlayers[nCntBalloon].y, m_aPosPlayers[nCntBalloon].z);
			D3DXMatrixMultiply(&m_mtxBalloon[nCntBalloon], &m_mtxBalloon[nCntBalloon], &mtxTrans);

			// ワールドマトリックスの設定
			pDevice->SetTransform(D3DTS_WORLD, &m_mtxBalloon[nCntBalloon]);

			// UIのマトリックス情報を取得
			mtxHoming = m_mtxBalloon[nCntBalloon];

			// ワールドマトリックスの設定
			pDevice->SetTransform(D3DTS_WORLD, &mtxHoming);

			// 吹き出しの描画
			if (m_apBalloon[nCntBalloon] != NULL && m_aBalloonState[nCntBalloon] != BALLOONSTATE_NOTDISP)
			{
				m_apBalloon[nCntBalloon]->Draw(mtxHoming);
			}
		}
	}
	else
	{
		for (int nCntBalloon = 1; nCntBalloon >= 0; nCntBalloon--)
		{
			D3DXMATRIX mtxTrans;	// 計算用マトリックス
			D3DXMATRIX mtxView;		// ビューマトリックスの取得
			D3DXMATRIX mtxHoming;	// ホーミング用マトリックスの格納

			// 親となるマトリックスを設定
			D3DXMatrixIdentity(&m_mtxBalloon[nCntBalloon]);

			// ビューマトリックスを取得する
			pDevice->GetTransform(D3DTS_VIEW, &mtxView);

			// ポリゴンをカメラに対して正面に向ける
			D3DXMatrixInverse(&m_mtxBalloon[nCntBalloon], NULL, &mtxView);	//逆行列を求める

			m_mtxBalloon[nCntBalloon]._41 = 0.0f;		//マトリックス(行列)の内容
			m_mtxBalloon[nCntBalloon]._42 = 0.0f;
			m_mtxBalloon[nCntBalloon]._43 = 0.0f;

			// 位置を反映
			D3DXMatrixTranslation(&mtxTrans, m_aPosPlayers[nCntBalloon].x, m_aPosPlayers[nCntBalloon].y, m_aPosPlayers[nCntBalloon].z);
			D3DXMatrixMultiply(&m_mtxBalloon[nCntBalloon], &m_mtxBalloon[nCntBalloon], &mtxTrans);

			// ワールドマトリックスの設定
			pDevice->SetTransform(D3DTS_WORLD, &m_mtxBalloon[nCntBalloon]);

			// UIのマトリックス情報を取得
			mtxHoming = m_mtxBalloon[nCntBalloon];

			// ワールドマトリックスの設定
			pDevice->SetTransform(D3DTS_WORLD, &mtxHoming);

			// 吹き出しの描画
			if (m_apBalloon[nCntBalloon] != NULL && m_aBalloonState[nCntBalloon] != BALLOONSTATE_NOTDISP)
			{
				m_apBalloon[nCntBalloon]->Draw(mtxHoming);
			}
		}
	}

	// タイトルに戻る案内を描画
	m_pTitleInfo->Draw();

	// ライトをオンにする
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);

	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);	// 比較方法を設定(条件に関わらず描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)
}

//=============================
// 次の吹き出しを設定
//=============================
void CTutorialUI::SetBalloon(BALLOON balloon, int nIdx)
{
	if (m_abEnableSet[nIdx] == true)
	{
		m_aBalloonNext[nIdx] = balloon;
		m_aSetCounter[nIdx] = 0;
		m_aBalloonState[nIdx] = BALLOONSTATE_REDUCATION;
		m_abEnableSet[nIdx] = false;
		if (nIdx == 0)
		{
			CManager::GetSound()->Play(CSound::SE_BALLOON_L);
		}
		else
		{
			CManager::GetSound()->Play(CSound::SE_BALLOON_R);
		}
	}
}

//=============================
// PHASE_START処理
//=============================
void CTutorialUI::UpdateStart(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	switch (m_nChangeCounter)
	{
	case 0:
		if (CManager::GetFade()->GetState() == CFade::STATE_FADENONE)
		{ // フェードが終了したら吹き出しをセット
			SetBalloon(BALLOON_000, 0);
			SetBalloon(BALLOON_001, 1);
			m_nChangeCounter++;
		}
		break;

	case 1:
		m_nPhaseCounter++;
		if (m_nPhaseCounter >= NEXT_BALLOON || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_002, 0);
			SetBalloon(BALLOON_003, 1);
			m_nChangeCounter++;
			m_nPhaseCounter = 0;
		}
		break;

	case 2:
		m_nPhaseCounter++;
		if (m_nPhaseCounter >= NEXT_BALLOON || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_004, 0);
			SetBalloon(BALLOON_005, 1);
			m_nChangeCounter++;
			m_nPhaseCounter = 0;
		}
		break;

	case 3:
		m_nPhaseCounter++;
		if (m_nPhaseCounter >= NEXT_BALLOON || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_006, 0);
			SetBalloon(BALLOON_007, 1);
			m_nChangeCounter++;
			m_nPhaseCounter = 0;
		}
		break;

	case 4:
		m_nPhaseCounter++;
		if (m_nPhaseCounter >= NEXT_BALLOON || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_008, 0);
			SetBalloon(BALLOON_009, 1);
			ResetBalloon();
			m_nChangeCounter = 0;
			m_nPhaseCounter = 0;
			m_phase = PHASE_MOVE;
			m_state = STATE_MOVE;

			float fValueX, fValueY = 0.0f;

			// 移動入力がされている場合モーション切り替え
			if (pKeyboard->GetPress(DIK_W) == true || pKeyboard->GetPress(DIK_A) == true || pKeyboard->GetPress(DIK_S) == true || pKeyboard->GetPress(DIK_D) == true
				|| pJoypad->GetLeftStickValue(&fValueX, &fValueY) == true)
			{
				static_cast<CTutorial*>(CManager::GetScene())->GetLeftPlayer()->SetMotion(CLeftPlayer::MOTIONTYPE_MOVE, true, FRAME);
			}
			if (pKeyboard->GetPress(DIK_I) == true || pKeyboard->GetPress(DIK_J) == true || pKeyboard->GetPress(DIK_K) == true || pKeyboard->GetPress(DIK_L) == true
				|| pJoypad->GetRightStickValue(&fValueX, &fValueY) == true)
			{
				static_cast<CTutorial*>(CManager::GetScene())->GetRightPlayer()->SetMotion(CRightPlayer::MOTIONTYPE_MOVE, true, FRAME);
			}

			// 目的地[cyan / orange]を設定
			m_apInduction[0] = CInduction::Create(CYANINDUCTION_POS, INIT_D3DVEC3, CInduction::TYPE_CYAN, SOLOINDUCTION_RADIUS, INDUCTION_HEIGHT);
			m_apInduction[1] = CInduction::Create(ORANGEINDUCTION_POS, INIT_D3DVEC3, CInduction::TYPE_ORANGE, SOLOINDUCTION_RADIUS, INDUCTION_HEIGHT);

			// 移動UIを設定[Lplayer]
			D3DXVECTOR3 posMoveLeft = m_aPosPlayers[0];
			float rotY = AngleNormalize(CManager::GetCamera()->GetRotation().y - HALF_D3DXPI);
			posMoveLeft.x += sinf(rotY) * MOVEUI_DISTANCE;
			posMoveLeft.z += cosf(rotY) * MOVEUI_DISTANCE;
			m_pLeftMove = CMoveUI::Create(CMoveUI::TYPE_LEFT, posMoveLeft);
			
			// 移動UIを設定[Rplayer]
			D3DXVECTOR3 posMoveRight = m_aPosPlayers[1];
			posMoveRight.x -= sinf(rotY) * MOVEUI_DISTANCE;
			posMoveRight.z -= cosf(rotY) * MOVEUI_DISTANCE;
			m_pRightMove = CMoveUI::Create(CMoveUI::TYPE_RIGHT, posMoveRight);

			// 矢印を設定
			SetArrow(CYANINDUCTION_POS, ORANGEINDUCTION_POS);
		}
		break;
	}
}

//=============================
// PHASE_MOVE処理
//=============================
void CTutorialUI::UpdateMove(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	bool abCollision[NUM_PLAYABLEPLAYER];	// それぞれの目的地での当たり判定
	CInduction::AREA_IN areaIn = CInduction::AREAIN_NONE;	// エリアとの判定
	// プレイヤー情報取得
	CLeftPlayer* pLeftPlayer = static_cast<CTutorial*>(CManager::GetScene())->GetLeftPlayer();
	CRightPlayer* pRightPlayer = static_cast<CTutorial*>(CManager::GetScene())->GetRightPlayer();

	// 移動UI位置の設定
	D3DXVECTOR3 posMoveLeft = m_aPosPlayers[0];
	float rotY = AngleNormalize(CManager::GetCamera()->GetRotation().y - HALF_D3DXPI);
	D3DXVECTOR3 rotMoveLeft = INIT_D3DVEC3;
	// 移動UI位置の設定
	D3DXVECTOR3 posMoveRight = m_aPosPlayers[1];
	D3DXVECTOR3 rotMoveRight = INIT_D3DVEC3;

	switch (m_nChangeCounter)
	{
	case 0:	// 目的地[cyan / orange]との判定を行う
		// 矢印の更新処理
		UpdateArrow(CYANINDUCTION_POS, ORANGEINDUCTION_POS);
		
		// 設定位置を計算
		posMoveLeft.x += sinf(rotY) * MOVEUI_DISTANCE;
		posMoveLeft.z += cosf(rotY) * MOVEUI_DISTANCE;
		rotMoveLeft.y = AngleNormalize(rotY + HALF_D3DXPI);
		
		// 移動UIの位置更新
		m_pLeftMove->SetPosition(posMoveLeft);
		m_pLeftMove->SetRotation(rotMoveLeft);

		// 設定位置を計算
		posMoveRight.x -= sinf(rotY) * MOVEUI_DISTANCE;
		posMoveRight.z -= cosf(rotY) * MOVEUI_DISTANCE;
		rotMoveRight.y = AngleNormalize(rotY + HALF_D3DXPI);

		// 移動UIの位置更新
		m_pRightMove->SetPosition(posMoveRight);
		m_pRightMove->SetRotation(rotMoveRight);

		for (int nInduction = 0; nInduction < NUM_PLAYABLEPLAYER; nInduction++)
		{
			abCollision[nInduction] = false;
		}
		for (int nInduction = 0; nInduction < NUM_PLAYABLEPLAYER; nInduction++)
		{
			if (m_apInduction[nInduction]->Collision(static_cast<CTutorial*>(CManager::GetScene())->GetLeftPlayer(),
				static_cast<CTutorial*>(CManager::GetScene())->GetRightPlayer()) == true)
			{
				abCollision[nInduction] = true;
				if (nInduction == 0)
				{ // LにOKを設定
					SetBalloon(BALLOON_OK_L, nInduction);
					m_abSetOK[nInduction] = true;
				
					// 矢印の破棄
					DestroyArrow(nInduction);
				}
				else if (nInduction == 1)
				{ // RにOKを設定
					SetBalloon(BALLOON_OK_R, nInduction);
					m_abSetOK[nInduction] = true;

					// 矢印の破棄
					DestroyArrow(nInduction);
				}
			}
		}

		if (m_abSetOK[0] == true && m_abSetOK[1] == true)
		{ // どちらもエリアに到達したら更新
			m_nChangeCounter++;
			m_nPhaseCounter = 0;
			
			// モーションを更新
			if (pLeftPlayer->GetMotionType() != CLeftPlayer::MOTIONTYPE_NUTORAL)
			{
				pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_NUTORAL, true, FRAME);
			}
			if (pRightPlayer->GetMotionType() != CRightPlayer::MOTIONTYPE_NUTORAL)
			{
				pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_NUTORAL, true, FRAME);
			}

			// 目的地[cyan / orange]を破棄
			for (int nInduction = 0; nInduction < NUM_PLAYABLEPLAYER; nInduction++)
			{
				if (m_apInduction[nInduction] != NULL)
				{
					m_apInduction[nInduction]->Release();
					m_apInduction[nInduction] = NULL;
				}
			}

			// 矢印の破棄
			DestroyArrow();

			// 移動UIを破棄
			m_pLeftMove->Release();
			m_pLeftMove = NULL;
			// 移動UIを破棄
			m_pRightMove->Release();
			m_pRightMove = NULL;
		}
		break;

	case 1:
		m_nPhaseCounter++;
		if (m_nPhaseCounter >= NEXT_OK || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_010, 0);
			SetBalloon(BALLOON_011, 1);
			m_nChangeCounter++;
			m_nPhaseCounter = 0;
			// 目的地[yellow]を設定
			m_apInduction[0] = CInduction::Create(YELLOWINDUCTION_POS, INIT_D3DVEC3, CInduction::TYPE_YELLOW, PAIRINDUCTION_RADIUS, INDUCTION_HEIGHT);

			// 矢印の用意
			SetArrow(YELLOWINDUCTION_POS, YELLOWINDUCTION_POS);
		}
		break;

	case 2:	// 目的地[yellow]との判定を行う
		// 矢印の更新処理
		UpdateArrow(YELLOWINDUCTION_POS, YELLOWINDUCTION_POS);
			
		// 黄色との判定を取得
		areaIn = m_apInduction[0]->CollisionYellow(static_cast<CTutorial*>(CManager::GetScene())->GetLeftPlayer(),
			static_cast<CTutorial*>(CManager::GetScene())->GetRightPlayer(),
			static_cast<CTutorial*>(CManager::GetScene())->GetBasePlayer());

		if (areaIn == m_areaInOld)
		{ // 同じ場合は早期リターン
			m_areaInOld = areaIn;
			return;
		}

		// 処理判定
		switch (areaIn)
		{
		case CInduction::AREAIN_ALL:	// 全員いる
			ResetBalloon();
			SetBalloon(BALLOON_OK_L, 0);
			SetBalloon(BALLOON_OK_R, 1);
			m_nChangeCounter++;
			m_nPhaseCounter = 0;
			// 目的地[yellow]を破棄
			for (int nInduction = 0; nInduction < NUM_PLAYABLEPLAYER; nInduction++)
			{
				if (m_apInduction[nInduction] != NULL)
				{
					m_apInduction[nInduction]->Release();
					m_apInduction[nInduction] = NULL;
				}
			}
			// 矢印の破棄
			DestroyArrow();

			// モーションを更新
			if (pLeftPlayer->GetMotionType() != CLeftPlayer::MOTIONTYPE_NUTORAL)
			{
				pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_NUTORAL, true, FRAME);
			}
			if (pRightPlayer->GetMotionType() != CRightPlayer::MOTIONTYPE_NUTORAL)
			{
				pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_NUTORAL, true, FRAME);
			}
			break;

		case CInduction::AREAIN_NONE:	// 誰もいない
			ResetBalloon();
			SetBalloon(BALLOON_010, 0);
			SetBalloon(BALLOON_011, 1);
			break;

		case CInduction::AREAIN_BASE:	// Bしかいない
			if (m_areaInOld != CInduction::AREAIN_NONE)
			{ // NONEの場合は吹き出しの変更無し
				m_nPhaseCounter = 0;
				// 吹き出しの状態をリセットして再設定
				ResetBalloon();
				SetBalloon(BALLOON_010, 0);
				SetBalloon(BALLOON_011, 1);
			}
			break;

		case CInduction::AREAIN_LR:	// LRのどちらかがいる
			ResetBalloon();
			SetBalloon(BALLOON_012, 0);
			SetBalloon(BALLOON_013, 1);
			break;
		}

		// 過去の情報を格納
		m_areaInOld = areaIn;
		break;

	case 3:
		m_nPhaseCounter++;
		if (m_nPhaseCounter >= NEXT_OK || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_014, 0);
			SetBalloon(BALLOON_015, 1);
			ResetBalloon();
			m_nChangeCounter = 0;
			m_nPhaseCounter = 0;
			m_phase = PHASE_COLORCHANGE;

			// 矢印の用意
			SetArrow(m_aPosPlayers[1], m_aPosPlayers[0]);
		}
		break;
	}
}

//=============================
// PHASE_COLORCHANGE処理
//=============================
void CTutorialUI::UpdateColorChange(void)
{
	// 矢印の用意
	SetArrow(m_aPosPlayers[1], m_aPosPlayers[0]);

	if (m_nChangeCounter != 0)
	{ // 1回以上ぶつかって色が換わった
		m_nChangeCounter = 0;
		m_nPhaseCounter = 0;
		m_phase = PHASE_COLORINFO;

		// 矢印の破棄
		DestroyArrow();
	}
}

//=============================
// PHASE_COLORINFO処理
//=============================
void CTutorialUI::UpdateColotInfo(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	
	switch (m_nChangeCounter)
	{
	case 0:	// 色変更からの待機
		m_nPhaseCounter++;
		if (m_nPhaseCounter >= NEXT_BALLOON || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_018, 0);
			SetBalloon(BALLOON_019, 1);
			ResetBalloon();
			m_nChangeCounter++;
			m_nPhaseCounter = 0;
		}
		break;

	case 1:	// 他案の提示
		m_nPhaseCounter++;
		if (m_nPhaseCounter >= NEXT_BALLOON || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_020, 0);
			SetBalloon(BALLOON_021, 1);
			ResetBalloon();
			m_nChangeCounter++;
			m_nPhaseCounter = 0;

			// アニメーション情報を追加
			for (int nAnim = 0; nAnim < NUM_PLAYABLEPLAYER; nAnim++)
			{
				m_apAnime[nAnim] = CBillboardAnim::Create(D3DXVECTOR3(m_aPosPlayers[nAnim].x, m_aPosPlayers[nAnim].y + ANIME_POSY, m_aPosPlayers[nAnim].z), ANIME_WIDTH, ANIME_HEIGHT);
				m_apAnime[nAnim]->SetAnimInfo(ANIME_WIDTH, ANIME_HEIGHT, ANIME_FRAME, ANIME_MAX, TEX_WIDTH, TEX_HEIGHT, true);
			}
			m_apAnime[0]->SetTextureIdx(CManager::GetTexture()->Register(m_apFileName[TYPE_ANIM_L]));
			m_apAnime[1]->SetTextureIdx(CManager::GetTexture()->Register(m_apFileName[TYPE_ANIM_R]));
		}
		break;

	case 2:	// アニメーション再生時間
		m_nPhaseCounter++;
		for (int nAnim = 0; nAnim < NUM_PLAYABLEPLAYER; nAnim++)
		{ // 位置更新
			m_apAnime[nAnim]->SetPosition(D3DXVECTOR3(m_aPosPlayers[nAnim].x, m_aPosPlayers[nAnim].y + ANIME_POSY, m_aPosPlayers[nAnim].z));	// 位置更新
		}

		if (m_nPhaseCounter >= NEXT_ANIME || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_022, 0);
			SetBalloon(BALLOON_023, 1);
			ResetBalloon();
			// フェーズ切り替え
			m_nChangeCounter = 0;
			m_nPhaseCounter = 0;
			m_phase = PHASE_ATTACK;

			// アニメーション情報を破棄
			for (int nAnim = 0; nAnim < NUM_PLAYABLEPLAYER; nAnim++)
			{ // 位置更新
				m_apAnime[nAnim]->Release();
				m_apAnime[nAnim] = NULL;
			}

			// 矢印を設定
			for (int nArrow = 0; nArrow < NUM_PLAYABLEPLAYER; nArrow++)
			{
				// 矢印の用意
				m_apArrow[nArrow] = CPolygon3D::Create(ARROW_POS, INIT_D3DVEC3, COLOR_WHITE, ARROW_WIDTH, ARROW_HEIGHT, CPolygon3D::CENTER_BUTTON);
				m_apArrow[nArrow]->SetTextureIdx(CManager::GetTexture()->Register(m_apFileName[nArrow]));
			}
			// 矢印の更新処理
			UpdateArrow(ENEMY_AREA_CEMTER, ENEMY_AREA_CEMTER);
			// 敵配置エリアの用意
			m_apInduction[0] = CInduction::Create(ENEMY_AREA_CEMTER, INIT_D3DVEC3, CInduction::TYPE_RED, PAIRINDUCTION_RADIUS, INDUCTION_HEIGHT);
		}
		break;
	}
}

//=============================
// PHASE_ATTACK処理
//=============================
void CTutorialUI::UpdateAttack(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	// 三角形情報
	CTriangle* pTriangle = static_cast<CTutorial*>(CManager::GetScene())->GetTriangle();
	
	// 攻撃UI情報
	D3DXVECTOR3 posAttackLeft = m_aPosPlayers[0];
	D3DXVECTOR3 posAttackRight = m_aPosPlayers[1];
	D3DXVECTOR3 rotAttackLeft = INIT_D3DVEC3;
	float rotY = AngleNormalize(CManager::GetCamera()->GetRotation().y - HALF_D3DXPI);
	
	switch (m_nChangeCounter)
	{
	case 0:	// 敵出現エリアへの移動
		// 矢印の更新処理
		UpdateArrow(ENEMY_AREA_CEMTER, ENEMY_AREA_CEMTER);

		// 赤いエリアに到達したら次のフェーズに移行
		if (m_apInduction[0]->Collision(static_cast<CTutorial*>(CManager::GetScene())->GetLeftPlayer(), static_cast<CTutorial*>(CManager::GetScene())->GetRightPlayer()) == true)
		{
			ResetBalloon();
			SetBalloon(BALLOON_OK_L, 0);
			SetBalloon(BALLOON_OK_R, 1);
			m_nChangeCounter++;
			m_nPhaseCounter = 0;

			// 矢印の破棄
			DestroyArrow();

			// シリンダー破棄
			m_apInduction[0]->Release();
			m_apInduction[0] = NULL;
		}
		break;

	case 1:	// OKからの変異
		m_nPhaseCounter++;
		if (m_nPhaseCounter >= NEXT_OK || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_024, 0);
			SetBalloon(BALLOON_025, 1);
			ResetBalloon();
			m_nChangeCounter++;
			m_nPhaseCounter = 0;
			EnemyGenerater();	// 敵を生成

			// 矢印の設定
			SetArrow(m_pVioletEnemy->GetPosition(), m_pGreenEnemy->GetPosition());
		}
		break;

	case 2:	// 敵を囲む判定
		// 矢印の更新
		UpdateArrow(m_pVioletEnemy->GetPosition(), m_pGreenEnemy->GetPosition());

		if (m_pGreenEnemy->GetDamageState() == CEnemy::DAMAGESTATE_DAMAGE && m_pVioletEnemy->GetDamageState() == CEnemy::DAMAGESTATE_DAMAGE)
		{ // 双方を囲む
			ResetBalloon();
			SetBalloon(BALLOON_026, 0);
			SetBalloon(BALLOON_027, 1);
			m_nChangeCounter++;
			m_nPhaseCounter = 0;
			m_state = STATE_ALL;

			// 攻撃表示の設定
			posAttackLeft.x += sinf(rotY) * MOVEUI_DISTANCE;
			posAttackLeft.z += cosf(rotY) * MOVEUI_DISTANCE;
			m_pLeftAttack = CAttackUI::Create(CAttackUI::TYPE_LEFT, posAttackLeft);
			// 攻撃表示の設定
			posAttackRight.x -= sinf(rotY) * MOVEUI_DISTANCE;
			posAttackRight.z -= cosf(rotY) * MOVEUI_DISTANCE;
			m_pRightAttack = CAttackUI::Create(CAttackUI::TYPE_RIGHT, posAttackRight);
		}
		EnemyGenerater();	// 敵を生成
		break;

	case 3:	// 攻撃処理
		// 矢印の更新
		UpdateArrow(m_pVioletEnemy->GetPosition(), m_pGreenEnemy->GetPosition());

		posAttackLeft.x += sinf(rotY) * MOVEUI_DISTANCE;
		posAttackLeft.z += cosf(rotY) * MOVEUI_DISTANCE;
		m_pLeftAttack->SetPosition(posAttackLeft);
		rotAttackLeft.y = AngleNormalize(rotY + HALF_D3DXPI);
		m_pLeftAttack->SetRotation(rotAttackLeft);

		posAttackRight.x -= sinf(rotY) * MOVEUI_DISTANCE;
		posAttackRight.z -= cosf(rotY) * MOVEUI_DISTANCE;
		m_pRightAttack->SetPosition(posAttackRight);
		m_pRightAttack->SetRotation(rotAttackLeft);

		if (m_pVioletEnemy->GetDamageState() == CEnemy::DAMAGESTATE_DEATH	// 紫の敵が死亡
			&& (pTriangle->GetType() == CTriangle::TYPE_G_G || pTriangle->GetType() == CTriangle::TYPE_G_N || pTriangle->GetType() == CTriangle::TYPE_G_V))	// 三角形が緑の状態で攻撃
		{
			ResetBalloon();
			SetBalloon(BALLOON_028_01, 0);
			SetBalloon(BALLOON_029, 1);
			m_nChangeCounter++;

			// 攻撃UIの破棄
			m_pLeftAttack->Release();
			m_pLeftAttack = NULL;
			m_pRightAttack->Release();
			m_pRightAttack = NULL;

			// 矢印の破棄
			DestroyArrow();
		}
		else if (m_pGreenEnemy->GetDamageState() == CEnemy::DAMAGESTATE_DEATH	// 緑の敵が死亡 
			&& (pTriangle->GetType() == CTriangle::TYPE_V_V || pTriangle->GetType() == CTriangle::TYPE_V_N || pTriangle->GetType() == CTriangle::TYPE_G_V))	// 三角形が紫の状態で攻撃
		{
			ResetBalloon();
			SetBalloon(BALLOON_028_02, 0);
			SetBalloon(BALLOON_029, 1);
			m_nChangeCounter++;

			// 攻撃UIの破棄
			m_pLeftAttack->Release();
			m_pLeftAttack = NULL;
			m_pRightAttack->Release();
			m_pRightAttack = NULL;

			// 矢印の破棄
			DestroyArrow();
		}
		EnemyGenerater();	// 敵を生成
		break;

	case 4:	// 攻撃の説明
		m_nPhaseCounter++;
		EnemyGenerater();	// 敵を生成
		if (m_nPhaseCounter >= NEXT_BALLOON || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_030, 0);
			SetBalloon(BALLOON_031, 1);
			ResetBalloon();
			m_nChangeCounter++;
			m_nPhaseCounter = 0;
		}
		break;

	case 5:	// ダメージフェーズへの遷移
		m_nPhaseCounter++;
		EnemyGenerater();	// 敵を生成
		if (m_nPhaseCounter >= NEXT_BALLOON || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_032, 0);
			SetBalloon(BALLOON_033, 1);
			ResetBalloon();
			m_nChangeCounter = 0;
			m_nPhaseCounter = 0;
			m_phase = PHASE_DAMAGE;

			// 敵を破棄
			DestroyEnemy();
		}
		break;
	}
}

//=============================
// PHASE_DAMAGE処理
//=============================
void CTutorialUI::UpdateDamage(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	// Bplayer情報
	CBasePlayer* pBasePlayer = static_cast<CTutorial*>(CManager::GetScene())->GetBasePlayer();

	switch (m_nChangeCounter)
	{
	case 0:	// UFOが被弾する||一定時間経過まで待機
		EnemyGenerater();	// 敵を生成
		m_nPhaseCounter++;
		if ((pBasePlayer->GetDamageState() == CBasePlayer::DAMAGESTATE_DAMAGE) 
			|| (m_nPhaseCounter >= NEXT_BALLOON || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true))
		{ // 被弾
			ResetBalloon();
			SetBalloon(BALLOON_002, 0);
			SetBalloon(BALLOON_003, 1);
			m_nChangeCounter++;
			m_nPhaseCounter = 0;
		}
		break;

	case 1:	// 被弾説明
		EnemyGenerater();	// 敵を生成
		m_nPhaseCounter++;
		if (m_nPhaseCounter >= NEXT_BALLOON || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_004, 0);
			SetBalloon(BALLOON_005, 1);
			ResetBalloon();
			m_nChangeCounter++;
			m_nPhaseCounter = 0;

			// 敵を破棄
			DestroyEnemy();
		}
		break;

	case 2:	// 終了案内
		m_nPhaseCounter++;
		if (m_nPhaseCounter >= NEXT_BALLOON || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_034, 0);
			SetBalloon(BALLOON_035, 1);
			ResetBalloon();
			m_nChangeCounter++;
			m_nPhaseCounter = 0;
		}
		break;

	case 3:	// 次のフェーズへの移行
		m_nPhaseCounter++;
		if (m_nPhaseCounter >= NEXT_BALLOON || pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)
		{ // 吹き出しをセット
			ResetBalloon();
			SetBalloon(BALLOON_036, 0);
			SetBalloon(BALLOON_037, 1);
			ResetBalloon();
			m_nChangeCounter++;
			m_nPhaseCounter = 0;

			// 矢印を設定
			for (int nArrow = 0; nArrow < NUM_PLAYABLEPLAYER; nArrow++)
			{
				// 矢印の用意
				m_apArrow[nArrow] = CPolygon3D::Create(ARROW_POS, INIT_D3DVEC3, COLOR_WHITE, ARROW_WIDTH, ARROW_HEIGHT, CPolygon3D::CENTER_BUTTON);
				m_apArrow[nArrow]->SetTextureIdx(CManager::GetTexture()->Register(m_apFileName[nArrow]));
			}
			// 矢印の更新処理
			UpdateArrow(MODESELECT_GAME, MODESELECT_TITLE);

			// モード選択エリアの用意
			m_pStartGame = CModeSelectUI::Create(CModeSelectUI::TYPE_GAME, MODESELECT_GAME);
			m_pReturnTitle = CModeSelectUI::Create(CModeSelectUI::TYPE_TITLE, MODESELECT_TITLE);
		}
		break;

	case 4:
		// 矢印の更新処理
		UpdateArrow(MODESELECT_GAME, MODESELECT_TITLE);
		break;
	}
}

//=============================
// 吹き出しの更新処理
//=============================
void CTutorialUI::UpdateBalloon(void)
{
	// それぞれのポリゴン位置に応じて描画順を変更
	D3DXVECTOR3 posCamera = CManager::GetCamera()->GetPosV();
	float fDistance[NUM_PLAYABLEPLAYER];

	for (int nCntBalloon = 0; nCntBalloon < NUM_PLAYABLEPLAYER; nCntBalloon++)
	{ // カメラとの距離を取得
		fDistance[nCntBalloon] = sqrtf((m_aPosPlayers[nCntBalloon].x - posCamera.x) * (m_aPosPlayers[nCntBalloon].x - posCamera.x) + (m_aPosPlayers[nCntBalloon].z - posCamera.z) * (m_aPosPlayers[nCntBalloon].z - posCamera.z));
	}

	if (fDistance[0] >= fDistance[1])
	{ // Lの方が奥にいる
		m_bSort = false;
	}
	else
	{ // Rの方が奥にいる
		m_bSort = true;
	}

	float fRate = 0.0f;	// カウンターの進行割合を格納

	for (int nCntBalloon = 0; nCntBalloon < NUM_PLAYABLEPLAYER; nCntBalloon++)
	{
		if (m_apBalloon[nCntBalloon] == NULL)
		{
			continue;
		}

		switch (m_aBalloonState[nCntBalloon])
		{
		case BALLOONSTATE_NONE:	// 通常

			break;

		case BALLOONSTATE_EXPANSION:	// 出現
			m_aSetCounter[nCntBalloon]++;
			fRate = (float)m_aSetCounter[nCntBalloon] / (float)SET_BALLOON;	// 割合取得

			// 情報更新
			m_apBalloon[nCntBalloon]->SetHeight((BALLOON_HEIGHT * fRate));	// 高さ
			m_apBalloon[nCntBalloon]->SetTexMinY(0.5f - fRate * 0.5f);	// 下端の幅
			m_apBalloon[nCntBalloon]->SetTexMaxY(0.5f + fRate * 0.5f);	// 下端の幅

			// 一定時間経過
			if (m_aSetCounter[nCntBalloon] >= SET_BALLOON)
			{
				m_aSetCounter[nCntBalloon] = 0;
				m_apBalloon[nCntBalloon]->SetHeight(BALLOON_HEIGHT);	// 高さ
				m_apBalloon[nCntBalloon]->SetTexMinY(0.0f);	// 下端の幅
				m_apBalloon[nCntBalloon]->SetTexMaxY(1.0f);	// 下端の幅
				m_aBalloonState[nCntBalloon] = BALLOONSTATE_NONE;
			}
			break;

		case BALLOONSTATE_REDUCATION:	// 縮小
			if (m_apBalloon[nCntBalloon]->GetHeight() <= 0.0f)
			{
				m_aBalloonState[nCntBalloon] = BALLOONSTATE_EXPANSION;
			}
			else
			{
				m_aSetCounter[nCntBalloon]++;
				fRate = (float)m_aSetCounter[nCntBalloon] / (float)SET_BALLOON;	// 割合取得
				fRate = (1.0f - fRate);	// 収縮用に正規化

				// 情報更新
				m_apBalloon[nCntBalloon]->SetHeight((BALLOON_HEIGHT * fRate));	// 高さ
				m_apBalloon[nCntBalloon]->SetTexMinY(0.5f - fRate * 0.5f);	// 下端の幅
				m_apBalloon[nCntBalloon]->SetTexMaxY(0.5f + fRate * 0.5f);	// 下端の幅

				// 一定時間経過
				if (m_aSetCounter[nCntBalloon] >= SET_BALLOON)
				{
					m_aSetCounter[nCntBalloon] = 0;
					m_apBalloon[nCntBalloon]->SetHeight(0.0f);	// 高さ
					m_apBalloon[nCntBalloon]->SetTexMinY(0.5f);	// 下端の幅
					m_apBalloon[nCntBalloon]->SetTexMaxY(0.5f);	// 下端の幅
					m_aBalloonState[nCntBalloon] = BALLOONSTATE_EXPANSION;
					m_apBalloon[nCntBalloon]->SetTextureIdx(CManager::GetTexture()->Register(m_apSpeechBalloon[m_aBalloonNext[nCntBalloon]]));
				}
			}
			break;

		case BALLOONSTATE_NOTDISP:	// 非表示

			break;
		}
	}
}

//=============================
// タイトルに戻る案内の更新処理
//=============================
void CTutorialUI::UpdateTitleInfo(void)
{
	D3DXCOLOR Alpha = m_pTitleInfo->GetColor();
	if (m_bAlpha == true)
	{
		Alpha.a += ALPHA_CHANGE;
		if (Alpha.a >= 1.0f)
		{
			m_bAlpha = false;
		}
	}
	else
	{
		Alpha.a -= ALPHA_CHANGE;
		if (Alpha.a <= 0.2f)
		{
			m_bAlpha = true;
		}
	}
	m_pTitleInfo->SetColor(Alpha);	// 透明度の変更を適応
}

//=============================
// 矢印の設定処理
//=============================
void CTutorialUI::SetArrow(D3DXVECTOR3 cyanDest, D3DXVECTOR3 orangeDest)
{
	for (int nArrow = 0; nArrow < NUM_PLAYABLEPLAYER; nArrow++)
	{
		// 矢印の用意
		m_apArrow[nArrow] = CPolygon3D::Create(ARROW_POS, INIT_D3DVEC3, COLOR_WHITE, ARROW_WIDTH, ARROW_HEIGHT, CPolygon3D::CENTER_BUTTON);
		m_apArrow[nArrow]->SetTextureIdx(CManager::GetTexture()->Register(m_apFileName[nArrow]));
	}

	// 矢印の更新処理
	UpdateArrow(cyanDest, orangeDest);
}

//=============================
// 矢印の更新処理
//=============================
void CTutorialUI::UpdateArrow(D3DXVECTOR3 cyanDest, D3DXVECTOR3 orangeDest)
{
	if (m_rotArrow[0] != NULL)
	{
		float fRot = atan2f(m_aPosPlayers[CModeSelectUI::TYPE_GAME].x - cyanDest.x, m_aPosPlayers[CModeSelectUI::TYPE_GAME].z - cyanDest.z);
		m_rotArrow[0].y = fRot;
	}

	if (m_rotArrow[1] != NULL)
	{
		float fRot = atan2f(m_aPosPlayers[CModeSelectUI::TYPE_TITLE].x - orangeDest.x, m_aPosPlayers[CModeSelectUI::TYPE_TITLE].z - orangeDest.z);
		m_rotArrow[1].y = fRot;
	}
}

//=============================
// 矢印の破棄処理
//=============================
void CTutorialUI::DestroyArrow(void)
{
	for (int nCntArrow = 0; nCntArrow < NUM_PLAYABLEPLAYER; nCntArrow++)
	{
		if (m_apArrow[nCntArrow] != NULL)
		{ // 矢印の破棄
			m_apArrow[nCntArrow]->Uninit();
			m_apArrow[nCntArrow] = NULL;
		}
	}
}

//=============================
// 矢印の破棄処理
//=============================
void CTutorialUI::DestroyArrow(int nIdx)
{
	if (m_apArrow[nIdx] != NULL)
	{ // 矢印の破棄
		m_apArrow[nIdx]->Uninit();
		m_apArrow[nIdx] = NULL;
	}
}

//=============================
// 敵の生成処理
//=============================
void CTutorialUI::EnemyGenerater(void)
{
	// 敵を生成
	if (m_pGreenEnemy == NULL)
	{ // 使用されていない場合
		m_pGreenEnemy = CRunning::Create(GREENENEMY_POS, INIT_D3DVEC3, CEnemy::TYPE_RUNNING);
		m_pGreenEnemy->SetColorType(CEnemy::COLORTYPE_GREEN);
	}
	else
	{ // 死亡判定を確認
		if (m_pGreenEnemy->GetDamageState() == CEnemy::DAMAGESTATE_DEATH)
		{
			m_pGreenEnemy = NULL;
			m_pGreenEnemy = CRunning::Create(GREENENEMY_POS, INIT_D3DVEC3, CEnemy::TYPE_RUNNING);
			m_pGreenEnemy->SetColorType(CEnemy::COLORTYPE_GREEN);
		}
	}
	if (m_pVioletEnemy == NULL)
	{ // 使用されていない場合
		m_pVioletEnemy = CRunning::Create(VIOLETENEMY_POS, INIT_D3DVEC3, CEnemy::TYPE_RUNNING);
		m_pVioletEnemy->SetColorType(CEnemy::COLORTYPE_VIOLET);
	}
	else
	{ // 死亡判定を確認
		if (m_pVioletEnemy->GetDamageState() == CEnemy::DAMAGESTATE_DEATH)
		{
			m_pVioletEnemy = NULL;
			m_pVioletEnemy = CRunning::Create(VIOLETENEMY_POS, INIT_D3DVEC3, CEnemy::TYPE_RUNNING);
			m_pVioletEnemy->SetColorType(CEnemy::COLORTYPE_VIOLET);
		}
	}
}

//=============================
// 敵の破棄処理
//=============================
void CTutorialUI::DestroyEnemy(void)
{
	// 敵を破棄
	if (m_pGreenEnemy != NULL)
	{
		CParticle::Create(m_pGreenEnemy->GetPosition(), CParticle::TYPE_SMOKE, COLOR_GREENENEMY, PARTICLE_LIFE);
		m_pGreenEnemy->Release();
		m_pGreenEnemy = NULL;
	}
	if (m_pVioletEnemy != NULL)
	{
		CParticle::Create(m_pVioletEnemy->GetPosition(), CParticle::TYPE_SMOKE, COLOR_VIOLETENEMY, PARTICLE_LIFE);
		m_pVioletEnemy->Release();
		m_pVioletEnemy = NULL;
	}
}