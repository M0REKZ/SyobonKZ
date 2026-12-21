
#include "global_vars.h"
#include <levels/levels.h>
#include "main.h"
#include "entities.h"
#include "title.h"
#include "player.h"
#include "blocks.h"
#include "effects.h"
#include "objects.h"
#include "lifts.h"
#include "pause.h"
#include "config.h"
#include "loadg.h"
#include "backgrounds.h"

std::unordered_map<std::string, SDL_Surface *> apGlobalTexts;

bool pauseKeyPressed = false;
bool can_save_config = false; //for loading errors

// プログラムは WinMain から始まります
// Changed to ansi c++ main()
// +KZ: Changed to SDL_main :p

#ifdef __ANDROID__
extern "C" int SDL_main(int argc, char *argv[])
#else
int main(int argc, char *argv[])
#endif
{
	#ifdef __ANDROID__
		SDL_SetEventFilter(HandleAppEvents, NULL);
	#endif	
	parseArgs(argc, argv);

	//+KZ: --help
	if(HelpFlagHandled)
		return 0;
	
	if (DxLib_Init() == -1)
	{
		printf("ERROR INIT DXLIB\n");
		return 1;
	}

	// 全ロード
	loadg();

	// フォント
	SetFontSize(20); //this will make font size 20 load into memory
	SetFontSize(16);
	// SetFontThickness(4) ;

	// ループ
	// for (maint=0;maint<=2;maint++){

	//+KZ: Create a loading screen
	SyobonKZFillRect(screen, nullptr, 0);
	DrawString(200, 200, "Loading...", GetColor(255, 255, 255));
	SyobonKZScreenFlip(screen);

	if(SyobonGlobalConfig.Fullscreen && !SyobonKZIsFullscreen())
	{
		SyobonKZToggleFullscreen();
	}

	//+KZ: init things that are too CPU consuming
	CreateEnemyMessageCache();
	CreatePlayerMessageCache();
	CreateGlobalTextCache();

	//+KZ: if we got here, we can safely save config and game progress
	can_save_config = true;

	MainLoop(); //+KZ

	// ＤＸライブラリ使用の終了処理
	exit(0);
}

// メイン描画 (Main rendering)
void rpaint()
{

	// ダブルバッファリング (Double buffering)
	setcolor(0, 0, 0);
	// if (stagecolor==1)setcolor(170,170,255);
	if (LevelType == ELevelType::OVERWORLD)
		setcolor(160, 180, 250);
	if (LevelType == ELevelType::UNDERGROUND)
		setcolor(10, 10, 10);
	if (LevelType == ELevelType::SKY)
		setcolor(160, 180, 250);
	if (LevelType == ELevelType::CASTLE)
		setcolor(10, 10, 10);
	if (LevelType == ELevelType::ICY)
	{
		setcolor(160, 180, 250);
	}
	if(LevelType == ELevelType::KAIZO_SYOBON_OVERWORLD_SLIP)
	{
		setcolor(110, 130, 200);
	}
	if (LevelType == ELevelType::SA_ALL_STARS_WATER)
	{
		setcolor(32, 57, 235);
	}
	if(LevelType == ELevelType::ICY ||
		LevelType == ELevelType::KAIZO_SYOBON_OVERWORLD_SLIP)
	{
		PlayerGroundType = EPlayerGroundType::SLIP;
	}
	else
	{
		PlayerGroundType = EPlayerGroundType::NORMAL;
	}

	if(LevelType == ELevelType::SA_ALL_STARS_WATER)
	{
		PlayerSwimMode = true;
	}
	else
	{
		PlayerSwimMode = false;
	}

	//: Clear screen
	FillScreen();

	if ((SyobonState == ESyobonGameState::IN_GAME && InGameInitialized >= 1) || SyobonState == ESyobonGameState::TITLE)
	{
		RenderBackground();

		RenderEffects();

		RenderLifts();

		//+KZ: added in SyobonKZ
		RenderObjectsBehind();

		RenderPlayer();

		mirror = 0;

		RenderEnemies();

		RenderBlocks();

		RenderWalls();

		RenderOverwritePipe(); //+KZ: ??

		RenderEnemiesTwo();

		HandlePlayerMessage();
		HandleEnemiesMessages();

		// メッセージブロック (Message Block)
		if (TextBoxTimer > 0)
		{
			ttmsg();
			if (TextBoxState == 1)
			{
				xx[0] = 1200;
				TextBoxSizeY += xx[0];
				if (TextBoxTimer == 1)
				{
					TextBoxTimer = 80000000;
					TextBoxState = 2;
				}
			} // 1

			else if (TextBoxState == 2)
			{
				TextBoxSizeY = 0;
				TextBoxState = 3;
				TextBoxTimer = 15 + 1;
				#ifdef SYOBON_WAIT_KEY_MSGBOX_FIX
				WaitKey();
				#endif
			}

			else if (TextBoxState == 3)
			{
				xx[0] = 1200;
				TextBoxSizeY += xx[0];
				#ifndef SYOBON_WAIT_KEY_MSGBOX_FIX
				if (TextBoxTimer == 15) //+KZ: WaitKey() works better above for emscripten
					WaitKey();
				#endif
				if (TextBoxTimer == 1)
				{
					TextBoxTimer = 0;
					TextBoxState = 0;
					TextBoxSizeY = 0;
				}
			} // 1

			TextBoxTimer--;
		} // tmsgtm

		// メッセージ (Message)
		if (WarpZoneMessageState >= 1) //+KZ: 1-2 Warp zone
		{
			setfont(20, 4);
			if (WarpZoneMessageState == 1)
			{
				DrawGraphZ(126, 100, apGlobalTexts["WELCOME TO OWATA ZONE"]);
				for (t2 = 0; t2 <= 2; t2++)
					DrawGraphZ(88 + t2 * 143, 210, apGlobalTexts["1"]);
			}
			setfont(20, 5);
		} // mainmsgtype>=1

		// 画面黒 (Black screen)
		if (blacktm > 0)
		{
			blacktm--;
			fillrect(0, 0, fxmax, fymax);
			if (blacktm == 0)
			{
				if (blackx == 1)
				{
					InGameInitialized = 0;
				}
			}

		} // blacktm
	}

	if (SyobonState == ESyobonGameState::CREDITS)
	{

		setcolor(255, 255, 255);
		DrawGraphZ(240 - 13 * 20 / 2, xx[12] / 100, apGlobalTexts["制作・プレイに関わった方々"]);
		DrawGraphZ(240 - 9 * 20 / 2, xx[13] / 100, apGlobalTexts["ステージ１　プレイ"]);
		DrawGraphZ(240 - 6 * 20 / 2, xx[14] / 100, apGlobalTexts["先輩　Ｘ～Ｚ"]);
		DrawGraphZ(240 - 9 * 20 / 2, xx[15] / 100, apGlobalTexts["ステージ２　プレイ"]);
		DrawGraphZ(240 - 8 * 20 / 2, xx[16] / 100, apGlobalTexts["友人　willowlet "]);
		DrawGraphZ(240 - 9 * 20 / 2, xx[17] / 100, apGlobalTexts["ステージ３　プレイ"]);
		DrawGraphZ(240 - 8 * 20 / 2, xx[18] / 100, apGlobalTexts["友人　willowlet "]);
		DrawGraphZ(240 - 9 * 20 / 2, xx[19] / 100, apGlobalTexts["ステージ４　プレイ"]);
		DrawGraphZ(240 - 6 * 20 / 2, xx[20] / 100, apGlobalTexts["友人２　ann "]);
		DrawGraphZ(240 - 3 * 20 / 2, xx[21] / 100, apGlobalTexts["ご協力"]);
		DrawGraphZ(240 - 3 * 20 / 2, xx[22] / 100, apGlobalTexts["Ｔ先輩"]);
		DrawGraphZ(240 - 3 * 20 / 2, xx[23] / 100, apGlobalTexts["Ｓ先輩"]);
		DrawGraphZ(240 - 6 * 20 / 2, xx[24] / 100, apGlobalTexts["動画技術提供"]);
		DrawGraphZ(240 - 3 * 20 / 2, xx[25] / 100, apGlobalTexts["Ｋ先輩"]);
		DrawGraphZ(240 - 16 * 20 / 2, xx[26] / 100, apGlobalTexts["動画キャプチャ・編集・エンコード"]);
		DrawGraphZ(240 - 5 * 20 / 2, xx[27] / 100, apGlobalTexts["willowlet "]);
		DrawGraphZ(240 - 16 * 20 / 2, xx[28] / 100, apGlobalTexts["プログラム・描画・ネタ・動画編集"]);
		DrawGraphZ(240 - 2 * 20 / 2, xx[29] / 100, apGlobalTexts["ちく"]);

		DrawGraphZ(240 - 22 * 20 / 2, xx[30] / 100, apGlobalTexts["プレイしていただき　ありがとうございました〜"]);
	}
	// Showing lives
	if (SyobonState == ESyobonGameState::LIVES_SPLASH)
	{

		setc0();
		FillScreen();

		SetFontSize(16);
		SetFontThickness(4);

		drawimage(Sliced_GFX[0][0], 190, 190);
		DrawFormatString(230, 200, GetColor(255, 255, 255), " × %d",
						 PlayerLives);
	}
	// タイトル (Title)
	if (SyobonState == ESyobonGameState::TITLE)
	{
		RenderTitleScreen();
	}
	if(SyobonState == ESyobonGameState::PAUSE)
	{
		RenderPauseState();
	}
	SyobonKZScreenFlip(screen);

	if(GetKeyState(KEY_INPUT_F9))
	{
		if(!ScreenshotKeyState)
		{
			const char * pBasePath = GetSavePath();
			if(pBasePath)
			{
				char temppath[512] = {0};
				//+KZ: yes im just overwriting for now
				if(snprintf(temppath, sizeof(temppath), "%s/screenshot.bmp", pBasePath) >= 0)
					SDL_SaveBMP(screen, temppath);
			}
			ScreenshotKeyState = true;
		}
	}
	else
	{
		ScreenshotKeyState = false;
	}

	#ifdef SYOBONKZ_USE_SDL3

	{
		static IMG_AnimationEncoder * AnimationEncoder = nullptr;
		if(GetKeyState(KEY_INPUT_F8))
		{
			if(!GIFKeyState)
			{
				if(!AnimationEncoder)
				{
					const char * pBasePath = GetSavePath();
					if(pBasePath)
					{
						char temppath[512] = {0};
						//+KZ: yes im just overwriting for now
						if(snprintf(temppath, sizeof(temppath), "%s/recording.gif", pBasePath) >= 0)
							AnimationEncoder = IMG_CreateAnimationEncoder(temppath);
					}
				}
				else
				{
					IMG_CloseAnimationEncoder(AnimationEncoder);
					AnimationEncoder = nullptr;
				}
				GIFKeyState = true;
			}
		}
		else
		{
			GIFKeyState = false;
		}

		if(AnimationEncoder)
		{
			// 30-fps
			int local_fps = 1000 / 30;
			if (CheckHitKey(KEY_INPUT_SPACE) == 1)
			{
				int local_fps = 1000 / 60;
			}
			IMG_AddAnimationEncoderFrame(AnimationEncoder, screen, local_fps);
		}
	}

	#endif

} // rpaint()

// メインプログラム (Main Program)
void Mainprogram()
{

	stimeZ = long(GetNowCount());

	if (ending == 1)
		SyobonState = ESyobonGameState::CREDITS;

	// キー (Key)

	if (SyobonState == ESyobonGameState::IN_GAME && TextBoxState == 0)
	{

		//+KZ: Init
		if (InGameInitialized == 0)
		{
			InGameInitialized = 1;
			WarpZoneMessageState = 0;

			LevelType = ELevelType::OVERWORLD;
			PlayerX = 5600;
			PlayerY = 32000;
			PlayerLookingDirection = LOOKING_RIGHT;
			PlayerHealth = 1;
			PlayerVelX = 0;
			PlayerVelY = 0;
			PlayerSizeX = 3000;
			PlayerSizeY = 3600;

			PlayerState = EPlayerState::PLAYING;

			fx = 0;
			fy = 0;
			fzx = 0;
			stageonoff = 0;

			// チーターマン　入れ (Cheetahmen)
			//bgmchange(Music[1]);

			stagecls();

			stage();

			// ランダムにさせる (Make it random)
			if (SyobonRandomMode == 1)
			{
				for (t = 0; t < BLOCK_MAX; t++)
				{
					if (SyobonRand(3) <= 1)
					{
						BlockX[t] = (SyobonRand(500) - 1) * 29 * 100;
						BlockY[t] = SyobonRand(14) * 100 * 29 - 1200;
						BlockType[t] = (EBlockType)SyobonRand(142);
						if ((int)BlockType[t] >= 9 && (int)BlockType[t] <= 99)
						{
							BlockType[t] = (EBlockType)SyobonRand(8);
						}
						BlockSubType[t] = (EBlockSubType)SyobonRand(4);
					}
				}
				for (t = 0; t < ENEMY_APPEAR_MAX; t++)
				{
					if (SyobonRand(2) <= 1)
					{
						EnemyAppearX[t] = (SyobonRand(500) - 1) * 29 * 100;
						EnemyAppearY[t] = SyobonRand(15) * 100 * 29 - 1200 - 3000;
						if (SyobonRand(6) == 0)
						{
							EnemyAppearType[t] = (EEnemyType)SyobonRand(9);
						}
					}
				}

				LiftCount = 0;
				t = LiftCount;
				LiftX[t] = PlayerX + fx;
				LiftY[t] = (13 * 29 - 12) * 100;
				LiftSizeX[t] = 30 * 100;
				LiftInteractType[t] = ELiftInteractType::NONE;
				LiftMovementType[t] = ELiftMovementType::NONE;
				LiftVelY[t] = 0;
				LiftType[t] = ELiftType::YELLOW;
				LiftCount++;

				if (SyobonRand(4) == 0)
					LevelType = (ELevelType)SyobonRand(5);
			}

			//+KZ: Fix Nyassun after credits
			//	https://github.com/M0REKZ/SyobonKZ/issues/29
			xx[26] = 0;
		} // zxon

		HandlePlayer();

		// キー入力初期化 (Key input initialization)
		// for (t=0;t<=6;t++)
		PlayerAction.Accel = 0;
		PlayerAction.PressingDirection = 0;

		HandleLifts();

		HandleEffects();

		PlaceEnemies();
		HandleEnemies();

		// スクロール (Scroll)
		// xx[0]=xx[0];
		// x
		if (kscroll != 1 && kscroll != 2)
		{
			switch(currentGame)
			{
			case EShobonActionGame::SHOBON_ACTION_1_AND_2:
			case EShobonActionGame::KAIZO_SYOBON:
			case EShobonActionGame::SYOBON_ACTION_JAM:
				xx[2] = PlayerScrollCenterX;
				xx[3] = 0;
				xx[1] = xx[2];
				if (PlayerX > xx[1] && fzx < scrollx)
				{
					xx[5] = PlayerX - xx[1];
					PlayerX = xx[1];
					fx += xx[5];
					fzx += xx[5];
					//if (xx[1] <= 5000) //mascrollmax is never changed
					//	xx[3] = 1;
				}
				break;
			//SA3 camera can go back
			case EShobonActionGame::SYOBON_ACTION_3:
			case EShobonActionGame::SYOBONKZ_TRUE_ACTION:
				xx[2] = PlayerScrollCenterX;
				xx[3] = 0;
				xx[1] = xx[2];

				xx[5] = PlayerX - PlayerScrollCenterX;
				if(PlayerX - PlayerScrollCenterX > 0)
				{
					if((fzx < scrollx))
					{
						fx += PlayerX - PlayerScrollCenterX;
						fzx += PlayerX - PlayerScrollCenterX;
						PlayerX = PlayerScrollCenterX;
					}
				}
				else
				{
					if((fzx > 0))
					{
						fx += PlayerX - PlayerScrollCenterX;
						fzx += PlayerX - PlayerScrollCenterX;
						PlayerX = PlayerScrollCenterX;
					}
				}

				if(fx < 0)
					fx = 0;
				if(fzx < 0)
					fzx = 0;
					
				if(PlayerX < 0)
					PlayerX = 0;
				break;

			//should be never handled
			case EShobonActionGame::SYOBONKZ_CREDITS:
				break;
			}
		} // kscroll

	} // if (mainZ==1){

	// スタッフロール (Staff Roll)
	if (SyobonState == ESyobonGameState::CREDITS)
	{
		SyobonStateTimer++;

		xx[7] = 46;
		if (CheckHitKey(KEY_INPUT_1) == 1)
		{
			exit(0);
		}
		if (CheckHitKey(KEY_INPUT_SPACE) == 1)
		{
			for (t = 0; t <= xx[7]; t += 1)
			{
				xx[12 + t] -= 300;
			}
		}

		if (SyobonStateTimer <= 1)
		{
			SyobonStateTimer = 2;
			bgmchange(Music[5]);
			xx[10] = 0;
			for (t = 0; t <= xx[7]; t += 1)
			{
				xx[12 + t] = 980000;
			}
			// for (t=0;t<=xx[7];t+=2){xx[12+t]=46000;}
			xx[12] = 460;
			xx[13] = 540;
			xx[14] = 590;
			xx[15] = 650;
			xx[16] = 700;
			xx[17] = 760;
			xx[18] = 810;
			xx[19] = 870;
			xx[20] = 920;

			xx[21] = 1000;
			xx[22] = 1050;
			xx[23] = 1100;
			xx[24] = 1180;
			xx[25] = 1230;

			xx[26] = 1360;
			xx[27] = 1410;
			xx[28] = 1540;
			xx[29] = 1590;

			xx[30] = 1800;

			for (t = 0; t <= xx[7]; t += 1)
			{
				xx[12 + t] *= 100;
			}
		}

		xx[10] += 1;
		for (t = 0; t <= xx[7]; t += 1)
		{
			xx[12 + t] -= 100;
		} // t

		if (xx[30] == -200)
		{
			bgmchange(Music[5]);
		}
		if (xx[30] <= -400)
		{
			//SyobonState = ESyobonGameState::TITLE;
			GoToTitleScreen(); //+KZ
			PlayerLives = 2;
			SyobonStateTimer = 0;
			ending = 0;
		}

	} // mainZ==2

	if (SyobonState == ESyobonGameState::LIVES_SPLASH)
	{
		SyobonStateTimer++;

		if (fast == 1)
			SyobonStateTimer += 2;
		if (SyobonStateTimer >= 30)
		{
			SyobonStateTimer = 0;
			SyobonState = ESyobonGameState::IN_GAME;
			InGameInitialized = 0;
		}
	} // if (mainZ==10){

	// タイトル (Title)
	//+KZ: This is the part that handles pressed keys in title
	if (SyobonState == ESyobonGameState::TITLE)
	{
		HandleTitleKeys();
		UpdateTitleScreen();
	} // 100

	if(SyobonState == ESyobonGameState::PAUSE)
	{
		HandlePauseState();
	}	

	// 描画 (Drawing)
	rpaint();

	// 30-fps
	xx[0] = 30;
	if (CheckHitKey(KEY_INPUT_SPACE) == 1)
	{
		xx[0] = 60;
	}
	//+KZ: on emscripten FPS is done differently and this line is useless, check MainloopEmscripten()
	wait2(stimeZ, long(GetNowCount()), 1000 / xx[0]);

	// SyobonWait(20);

	if (CheckHitKey(KEY_INPUT_ESCAPE) == 1)
	{
		if(!pauseKeyPressed)
		{
			TogglePauseState(EPauseState::PAUSE);
		}
		pauseKeyPressed = true;
	}
	else
	{
		pauseKeyPressed = false;
	}

} // Mainprogram()

// タイマー測定 (Timer measurement)
void wait2(long starttime, long endtime, int FLAME_TIME)
{
	if (endtime - starttime < FLAME_TIME)
		SyobonWait(FLAME_TIME - (endtime - starttime));
}

// 乱数作成 (Random number generation)
int SyobonRand(int Rand)
{
	return rand() % Rand;
}

// 終了 (End)
void deinit()
{
	setc0();
	FillScreen();
	DrawString(200, 200, "EXITING...", GetColor(255, 255, 255));
	SyobonKZScreenFlip(screen);

	if(can_save_config)
		SaveConfig();

	// SURFACES
	for (t = 0; t < 51; t++)
		SyobonKZFreeImage(Main_GFX[t]);
	for (int i = 0; i < 161; i++)
		for (int j = 0; j < 8; j++)
			SyobonKZFreeImage(Sliced_GFX[i][j]);

	//+KZ: destroy custom surfaces
	// SURFACES
	for (t = 0; t < MAIN_GFX_KZ_MAX; t++)
	{
		SyobonKZFreeImage(Main_GFX_KZ[t]);
	}
	for (int i = 0; i < SLICED_GFX_KZ_MAX; i++)
	{
		SyobonKZFreeImage(Sliced_GFX_KZ[i]);
	}

	//+KZ: Destroy surfaces cache
	DestroyEnemyMessageCache();
	DestroyPlayerMessageCache();
	DestroyGlobalTextCache();
	//--

	// SOUNDS
	for (int i = 1; i < 6; i++)
		SyobonKZFreeMusic(Music[i]);
	for (int i = 1; i < 19; i++)
		SyobonKZFreeChunk(Sounds[i]);
	//--

	// Font
	for (int i = 0; i < FONT_MAX; i++)
	{
		TTF_CloseFont(font[i][0]);
		TTF_CloseFont(font[i][1]);
	}

	// Joystick
	SyobonKZJoystickClose(joystick);

	// Destroy game screen surface
	SyobonKZFreeImage(screen);

	// Close libraries
	SyobonKZImageQuit();
	TTF_Quit();
	SyobonKZAudioQuit();
	SyobonKZQuit();
}
// 画像関係 (Image related)
//{
// 色かえ(指定) (Color change (specified))
void setcolor(int red, int green, int blue)
{
	color = GetColor(red, green, blue);
	gfxcolor = GetGFXColor(red, green, blue);
}

// 色かえ(黒)(白) (Color change (black) (white))
// +KZ: using macros for setc0() and setc1() now

// 線 (Line)
void drawline(int a, int b, int c, int d)
{
	SyobonKZLineColor(screen, a, b, c, d, gfxcolor);
}

// 四角形(塗り無し) (Rectangle (unfilled))
void drawrect(int a, int b, int c, int d)
{
	SyobonKZRectangleColor(screen, a, b, a + c - 1, b + d - 1, gfxcolor);
}

// 四角形(塗り有り) (Rectangle (with fill))
void fillrect(int a, int b, int c, int d)
{
	SyobonKZBoxColor(screen, a, b, a + c - 1, b + d - 1, gfxcolor);
}

// 円(塗り無し) (Circle (unfilled))
void drawarc(int a, int b, int c, int d)
{
	SyobonKZEllipseColor(screen, a, b, c, d, gfxcolor);
}

// 円(塗り有り) (Circle (filled))
void fillarc(int a, int b, int c, int d)
{
	SyobonKZFilledEllipseColor(screen, a, b, c, d, gfxcolor);
}

void FillScreen()
{
	SyobonKZFillRect(screen, 0, color);
}

// 画像の読み込み (Image loading)
//+KZ: the two loadimage functions were not used

// 画像表示 (Image display)
void drawimage(SDL_Surface *mx, int a, int b)
{
	if (mirror == 0)
		DrawGraph(a, b, mx, TRUE);
	if (mirror == 1)
		DrawTurnGraph(a, b, mx, TRUE);
}

void drawimage(SDL_Surface *mx, int a, int b, int c, int d, int e, int f)
{
	SDL_Surface *m;
	m = DerivationGraph(c, d, e, f, mx);
	if (mirror == 0)
		DrawGraph(a, b, m, TRUE);
	if (mirror == 1)
		DrawTurnGraph(a, b, m, TRUE);
	SyobonKZFreeImage(m);
}

/*
//文字
void str(char d[],int a,int b){
//char d[]=c;
DrawString(a,b,d,color);
}
*/

// 文字 (Letter)
void str(std::string x, int a, int b)
{
	// char d[]="あ";
	DrawString(a, b, x.c_str(), color);
	// DrawString(10,10,xs[3].c_str(),color);

	xx[2] = 4;
}

/*
//数値を文字に変換
void strchange(string x,int a){
}
*/

/*
//中央にあわせる//(font)
void str1(String c,int r,int b){
int a=0,x=0;
int d=6;

//x=c.length()*d;//tiny.6
x=r*d;
a=120-x/2;

g.drawString(c,a,b);
}
*/

// string→int
/*
char str[] = "12345";
int num;

num = atoi(str);
*/

// 文字ラベル変更 (Change text label)
// +KZ: Why is this empty?
void setfont(int a)
{
	/*
	if (a==0)g.setFont(Font.getFont(Font.SIZE_TINY));
	if (a==1)g.setFont(Font.getFont(Font.SIZE_SMALL));
	if (a==2)g.setFont(Font.getFont(Font.SIZE_MEDIUM));
	if (a==3)g.setFont(Font.getFont(Font.SIZE_LARGE));
	*/
}

// 音楽再生 (Music playback)
void PlaySound(SyobonKZChunk *x)
{
	PlaySoundMem(x, DX_PLAYTYPE_BACK);
}

//+KZ: stacecls, stage and stagep moved to levels.cpp

// BGM変更 (Change background music)
void bgmchange(SyobonKZMusic *x)
{
	if(!sound) //game is muted
        return;

	SyobonKZHaltMusic();
	// Music[0]=0;
	Music[0] = x;
	SyobonKZPlayMusic(Music[0], -1);

	if (x == Music[2])
		SyobonKZVolumeMusic(SYOBONKZ_MAX_VOLUME * 40 / 100);
	else
		SyobonKZVolumeMusic(SYOBONKZ_MAX_VOLUME * 50 / 100);
} // bgmchange()

// メッセージ (Message)
void ttmsg()
{
	#define txmsg(string, line) DrawGraphZ(66, 46 + line * 24, apGlobalTexts[string]);

	xx[1] = 6000 / 100;
	xx[2] = 4000 / 100;
	if (TextBoxState == 1 || TextBoxState == 2)
	{
		setc0();
		fillrect(xx[1], xx[2], 360, TextBoxSizeY / 100);
		setc1();
		drawrect(xx[1], xx[2], 360, TextBoxSizeY / 100);
	}
	if (TextBoxState == 2)
	{
		// フォント
		// From Syobon Action All Stars
		if (currentGame == EShobonActionGame::SYOBON_ACTION_3)
		{
			setfont(18, 11);
		}
		else
		{
			setfont(20, 5);
		}

		if (TextBoxMessageID == 0)
		{
			setc1();
			// フォント
			setfont(20, 5);
			txmsg("テスト　hoge", 0);
		}

		if (TextBoxMessageID == 1)
		{
			setc1();
			//txmsg("", 0);
			txmsg("ステージ 1 より", 0);
			txmsg("特殊的なものが増えたので", 1);
			txmsg("気をつけてくれよ〜", 2);
			txmsg("後、アイテムの一部を利用するかも…", 4);
			txmsg("                       ちく より", 6);
		}

		if (TextBoxMessageID == 2)
		{
			txmsg("            ？が必要です ", 3);
			txmsg("                         m9(^Д^)", 6);
		}

		if (TextBoxMessageID == 3)
		{
			txmsg("   別にコインに意味ないけどね ", 3);
			txmsg("                      (・ω・ )ﾉｼ", 6);
		}

		if (TextBoxMessageID == 4)
		{
			txmsg("この先に隠しブロックがあります ", 2);
			txmsg("注意してください !!", 4);
		}

		if (TextBoxMessageID == 5)
		{
			//txmsg("", 0);
			txmsg(" 前回よりも難易度を下げましたので", 1);
			txmsg(" 気楽にプレイしてください    ", 3);
			txmsg("                       ちく より", 6);
		}

		if (TextBoxMessageID == 6)
		{
			//txmsg("", 0);
			txmsg(" そこにいる敵のそばによると、      ", 1);
			txmsg(" 自分と一緒にジャンプしてくれます。",
				  2);
			txmsg("   可愛いですね。                  ", 3);
		}

		if (TextBoxMessageID == 7)
		{
			//txmsg("", 0);
			txmsg(" あの敵は連れて来れましたか?、     ", 1);
			txmsg(" 連れて来れなかった貴方は、        ", 2);
			txmsg(" そこの落とし穴から Let's dive!    ", 3);
		}

		//+KZ: 80 was missing?
		if (TextBoxMessageID == 8 || TextBoxMessageID == 80)
		{
			txmsg("そんな容易に", 1);
			txmsg("ヒントに頼るもんじゃないぜ", 2);
			txmsg("ほら、さっさと次行きな!!", 3);
		}

		if (TextBoxMessageID == 9)
		{
			txmsg(" 正真正銘のファイナルステージ。    ", 1);
			txmsg(" クリアすれば遂にエンディング!!    ", 2);
			txmsg(" その土管から戻ってもいいんだぜ?   ", 3);
		}

		if (TextBoxMessageID == 10)
		{
			txmsg(" 床が凍ってるから、すっごい滑るよ。",
				  1);
			//txmsg(" ", 2);
			//txmsg(" 　                      ", 3);
		}

		if (TextBoxMessageID == 100)
		{
			txmsg("え？私ですか？ ", 0);
			txmsg("いやぁ、ただの通りすがりの", 2);
			txmsg("ヒントブロックですよ〜", 3);
			txmsg("決して怪しいブロックじゃないですよ", 5);
			txmsg("                          (…チッ)", 6);
		}

		//Kaizo Syobon (SA: All Stars)
		if (TextBoxMessageID == 12)
		{
			txmsg("Welcome to Kaizo Syobon!", 0);
			txmsg("And...that's all I have to say.", 1);
			txmsg("Good luck!", 4);
		}
		if (TextBoxMessageID == 13)
		{
			txmsg("You beat level 1!", 0);
			txmsg("But it was just a piece of cake,", 1);
			txmsg("So good luck...", 2);
		}
		if (TextBoxMessageID == 14)
		{
			txmsg("Wow, you beat level 2?", 0);
			txmsg("Great job! But can you beat this", 1);
			txmsg("level?", 2);
			txmsg("Because this level has really", 3);
			txmsg("hard things...", 4);
		}
		if (TextBoxMessageID == 15)
		{
			txmsg("Hello! :3", 0);
		}
		if (TextBoxMessageID == 16)
		{
			txmsg("Welcome to level 4", 0);
			txmsg("Time to use some hard tricks", 1);
			txmsg("Good luck!", 2);
			txmsg("And don't forget: this is last", 3);
			txmsg("Level, and you're on the finish", 4);
			txmsg("Line!!!", 5);
		}
		if (TextBoxMessageID == 17)
		{
			txmsg("There are hidden blocks here.", 2);
			txmsg("Just search for them.", 3);
		}

		setfont(16, 4);
	} // 2

	if (TextBoxState == 3)
	{
		xx[5] = (((15 - 1) * 1200 + 1500) / 100 - TextBoxSizeY / 100);
		if (xx[5] > 0)
		{
			setc0();
			fillrect(xx[1], xx[2] + TextBoxSizeY / 100, 360, xx[5]);
			setc1();
			drawrect(xx[1], xx[2] + TextBoxSizeY / 100, 360, xx[5]);
		}
	}
	#undef txmsg

} // ttmsg

// フォント変更 (Change font)
void setfont(int x, int y)
{
	SetFontSize(x);
	SetFontThickness(y);
}

void CreateGlobalTextCache()
{
	//Warp zone
	apGlobalTexts["WELCOME TO OWATA ZONE"] = LoadGraph("text/main_25.bmp", false);
	apGlobalTexts["1"] = LoadGraph("text/main_50.bmp", false);

	// Credits
    apGlobalTexts["制作・プレイに関わった方々"] = LoadGraph("text/main_46.bmp", false);
    apGlobalTexts["ステージ１　プレイ"] = LoadGraph("text/main_45.bmp", false);
    apGlobalTexts["先輩　Ｘ～Ｚ"] = LoadGraph("text/main_34.bmp", false);
    apGlobalTexts["ステージ２　プレイ"] = LoadGraph("text/main_28.bmp", false);
    apGlobalTexts["友人　willowlet "] = LoadGraph("text/main_30.bmp", false);
    apGlobalTexts["ステージ３　プレイ"] = LoadGraph("text/main_40.bmp", false);
    apGlobalTexts["ステージ４　プレイ"] = LoadGraph("text/main_38.bmp", false);
    apGlobalTexts["友人２　ann "] = LoadGraph("text/main_36.bmp", false);
    apGlobalTexts["ご協力"] = LoadGraph("text/main_41.bmp", false);
    apGlobalTexts["Ｔ先輩"] = LoadGraph("text/main_48.bmp", false);
    apGlobalTexts["Ｓ先輩"] = LoadGraph("text/main_44.bmp", false);
    apGlobalTexts["動画技術提供"] = LoadGraph("text/main_43.bmp", false);
    apGlobalTexts["Ｋ先輩"] = LoadGraph("text/main_31.bmp", false);
    apGlobalTexts["動画キャプチャ・編集・エンコード"] = LoadGraph("text/main_27.bmp", false);
    apGlobalTexts["willowlet "] = LoadGraph("text/main_32.bmp", false);
    apGlobalTexts["プログラム・描画・ネタ・動画編集"] = LoadGraph("text/main_29.bmp", false);
    apGlobalTexts["ちく"] = LoadGraph("text/main_17.bmp", false);
    apGlobalTexts["プレイしていただき　ありがとうございました〜"] = LoadGraph("text/main_51.bmp", false);

	// Text boxes
	apGlobalTexts["テスト　hoge"] = LoadGraph("text/main_42.bmp", false);

	apGlobalTexts["ステージ 1 より"] = LoadGraph("text/main_33.bmp", false);
	apGlobalTexts["特殊的なものが増えたので"] = LoadGraph("text/main_26.bmp", false);
	apGlobalTexts["気をつけてくれよ〜"] = LoadGraph("text/main_23.bmp", false);
	apGlobalTexts["後、アイテムの一部を利用するかも…"] = LoadGraph("text/main_22.bmp", false);
	apGlobalTexts["                       ちく より"] = LoadGraph("text/main_8.bmp", false);

	apGlobalTexts["            ？が必要です "] = LoadGraph("text/main_20.bmp", false);
	apGlobalTexts["                         m9(^Д^)"] = LoadGraph("text/main_16.bmp", false);

	apGlobalTexts["   別にコインに意味ないけどね "] = LoadGraph("text/main_15.bmp", false);
	apGlobalTexts["                      (・ω・ )ﾉｼ"] = LoadGraph("text/main_14.bmp", false);

	apGlobalTexts["この先に隠しブロックがあります "] = LoadGraph("text/main_39.bmp", false);
	apGlobalTexts["注意してください !!"] = LoadGraph("text/main_13.bmp", false);

	apGlobalTexts[" 前回よりも難易度を下げましたので"] = LoadGraph("text/main_19.bmp", false);
	apGlobalTexts[" 気楽にプレイしてください    "] = LoadGraph("text/main_37.bmp", false);

	apGlobalTexts[" そこにいる敵のそばによると、      "] = LoadGraph("text/main_12.bmp", false);
	apGlobalTexts[" 自分と一緒にジャンプしてくれます。"] = LoadGraph("text/main_24.bmp", false);
	apGlobalTexts["   可愛いですね。                  "] = LoadGraph("text/main_49.bmp", false);

	apGlobalTexts[" あの敵は連れて来れましたか?、     "] = LoadGraph("text/main_11.bmp", false);
	apGlobalTexts[" 連れて来れなかった貴方は、        "] = LoadGraph("text/main_6.bmp", false);
	apGlobalTexts[" そこの落とし穴から Let's dive!    "] = LoadGraph("text/main_10.bmp", false);

	apGlobalTexts["そんな容易に"] = LoadGraph("text/main_35.bmp", false);
	apGlobalTexts["ヒントに頼るもんじゃないぜ"] = LoadGraph("text/main_9.bmp", false);
	apGlobalTexts["ほら、さっさと次行きな!!"] = LoadGraph("text/main_21.bmp", false);

	apGlobalTexts[" 正真正銘のファイナルステージ。    "] = LoadGraph("text/main_7.bmp", false);
	apGlobalTexts[" クリアすれば遂にエンディング!!    "] = LoadGraph("text/main_5.bmp", false);
	apGlobalTexts[" その土管から戻ってもいいんだぜ?   "] = LoadGraph("text/main_18.bmp", false);

	apGlobalTexts[" 床が凍ってるから、すっごい滑るよ。"] = LoadGraph("text/main_47.bmp", false);

	apGlobalTexts["え？私ですか？ "] = LoadGraph("text/main_3.bmp", false);
	apGlobalTexts["いやぁ、ただの通りすがりの"] = LoadGraph("text/main_2.bmp", false);
	apGlobalTexts["ヒントブロックですよ〜"] = LoadGraph("text/main_1.bmp", false);
	apGlobalTexts["決して怪しいブロックじゃないですよ"] = LoadGraph("text/main_4.bmp", false);
	apGlobalTexts["                          (…チッ)"] = LoadGraph("text/main_0.bmp", false);

	//Kaizo Syobon (SA: All Stars)
	apGlobalTexts["Welcome to Kaizo Syobon!"] = LoadGraph("text/kaizosyobon/messagebox_1.bmp", false);
	apGlobalTexts["And...that's all I have to say."] = LoadGraph("text/kaizosyobon/messagebox_2.bmp", false);
	apGlobalTexts["Good luck!"] = LoadGraph("text/kaizosyobon/messagebox_3.bmp", false);
	
	apGlobalTexts["You beat level 1!"] = LoadGraph("text/kaizosyobon/messagebox_4.bmp", false);
	apGlobalTexts["But it was just a piece of cake,"] = LoadGraph("text/kaizosyobon/messagebox_5.bmp", false);
	apGlobalTexts["So good luck..."] = LoadGraph("text/kaizosyobon/messagebox_6.bmp", false);
		
	apGlobalTexts["Wow, you beat level 2?"] = LoadGraph("text/kaizosyobon/messagebox_7.bmp", false);
	apGlobalTexts["Great job! But can you beat this"] = LoadGraph("text/kaizosyobon/messagebox_8.bmp", false);
	apGlobalTexts["level?"] = LoadGraph("text/kaizosyobon/messagebox_9.bmp", false);
	apGlobalTexts["Because this level has really"] = LoadGraph("text/kaizosyobon/messagebox_10.bmp", false);
	apGlobalTexts["hard things..."] = LoadGraph("text/kaizosyobon/messagebox_11.bmp", false);

	apGlobalTexts["Hello! :3"] = LoadGraph("text/kaizosyobon/messagebox_12.bmp", false);

	apGlobalTexts["Welcome to level 4"] = LoadGraph("text/kaizosyobon/messagebox_13.bmp", false);
	apGlobalTexts["Time to use some hard tricks"] = LoadGraph("text/kaizosyobon/messagebox_14.bmp", false);
	apGlobalTexts["Good luck!"] = LoadGraph("text/kaizosyobon/messagebox_15.bmp", false);
	apGlobalTexts["And don't forget: this is last"] = LoadGraph("text/kaizosyobon/messagebox_16.bmp", false);
	apGlobalTexts["Level, and you're on the finish"] = LoadGraph("text/kaizosyobon/messagebox_17.bmp", false);
	apGlobalTexts["Line!!!"] = LoadGraph("text/kaizosyobon/messagebox_18.bmp", false);

	apGlobalTexts["There are hidden blocks here."] = LoadGraph("text/kaizosyobon/messagebox_19.bmp", false);
	apGlobalTexts["Just search for them."] = LoadGraph("text/kaizosyobon/messagebox_20.bmp", false);
}

void DestroyGlobalTextCache()
{
    for(auto &pGlobalTxt : apGlobalTexts)
    {
        if(pGlobalTxt.second)
            SyobonKZFreeImage(pGlobalTxt.second);
    }
}
