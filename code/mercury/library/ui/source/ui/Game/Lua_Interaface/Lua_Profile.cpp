#include "stdafx.h"

#include "ui/UIDefines.h"
#include "ui/GameSaveSystem.h"
#include "ui/Game/UILua.h"
#include "ui/Game/Gadgets/UIFriendsList.h"
#include "ui/Graphics/Localisation/loc.h"

#include "ui/Game/Profiles/ProfileInterface.h"
#include "UI/Game/Profiles/GamerPictureManager.h"
#include "ui/Game/SaveSystem/SaveSystem.h"
#include "ui/Util/WideString.h"

#ifdef CFG_ALLOW_OPTIMIZE_OFF_UI
#pragma optimize("", off)
#endif

#ifndef CFG_GOLD
Debug::Bool g_UiProfileShowStates( "UI.Profiles.ShowStates", false, Debug::Persist() );
#endif

// ***
// Sorcery dependencies
// PRO_BLAGGED_NAME => "Player %d"
// ***

namespace UI
{

// ShowStates
static S32 ShowStates( lua_State* pState )
{
#ifdef CFG_GOLD
	lua_pushboolean( pState, false );
#else
	lua_pushboolean( pState, g_UiProfileShowStates );
#endif
	return 1;
}

// Flush
static S32 Flush( lua_State* pState )
{
	SysProfile::C_Manager::Instance().SetPrimaryPadNo( -1 );
	C_ProfileInterface::Instance().Flush();
	return 0;
}

// AllowProfileChanges
static S32 AllowProfileChanges( lua_State* pState )
{
	if ( lua_type( pState, 1 ) == LUA_TNONE )
	{
		lua_pushboolean( pState, C_ProfileInterface::Instance().AllowProfileChanges() );
		return 1;
	}

	if ( lua_type( pState, 1 ) != LUA_TBOOLEAN )
	{
		g_pUILua->StackDump( pState, "AllowProfileChanges( bool ) - incorrect arguments" );
		return 0;
	}

	C_ProfileInterface::Instance().AllowProfileChanges( lua_toboolean( pState, 1 ) != 0 );

	return 0;
}

// ActOnProfileChanges
static S32 ActOnProfileChanges( lua_State* pState )
{
	if ( lua_type( pState, 1 ) == LUA_TNONE )
	{
		lua_pushboolean( pState, C_ProfileInterface::Instance().ActOnProfileChanges() );
		return 1;
	}

	if ( lua_type( pState, 1 ) != LUA_TBOOLEAN )
	{
		g_pUILua->StackDump( pState, "ActOnProfileChanges( bool ) - incorrect arguments" );
		return 0;
	}

	C_ProfileInterface::Instance().ActOnProfileChanges( lua_toboolean( pState, 1 ) != 0 );

	return 0;
}

// ClearProfile
static S32 ClearProfile( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "ClearPadProfile( padNo ) - incorrect arguments" );
		return 0;
	}

	S32 sPadNo = (S32)lua_tonumber( pState, 1 );

	C_ProfileInterface::Instance().GetPadProfile( sPadNo ) = SysProfile::FullProfile();

	return 0;
}

// ReadPadProfile
static S32 ReadPadProfile( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "ReadPadProfile( padNo ) - incorrect arguments" );
		return 0;
	}

	S32 sPadNo = (S32)lua_tonumber( pState, 1 );

	SysProfile::C_Manager::Instance().GetProfile( sPadNo, C_ProfileInterface::Instance().GetPadProfile( sPadNo ) );

	return 0;
}

// PadProfileActive
static S32 PadProfileActive( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "PadProfileActive( padNo ) - incorrect arguments" );
		return 0;
	}

	S32 sPadNo = (S32)lua_tonumber( pState, 1 );

	lua_pushboolean( pState, C_ProfileInterface::Instance().PadProfileActive( sPadNo ) );

	return 1;
}

// PadProfileSignedIn
static S32 PadProfileSignedIn( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "PadProfileSignedIn( padNo ) - incorrect arguments" );
		return 0;
	}

	S32 sPadNo = (S32)lua_tonumber( pState, 1 );

	lua_pushboolean( pState, C_ProfileInterface::Instance().PadProfileOnline( sPadNo ) || C_ProfileInterface::Instance().PadProfileOffline( sPadNo ) );

	return 1;
}

// PadProfileBlagged
static S32 PadProfileBlagged( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "PadProfileBlagged( padNo ) - incorrect arguments" );
		return 0;
	}

	S32 sPadNo = (S32)lua_tonumber( pState, 1 );

	lua_pushboolean( pState, C_ProfileInterface::Instance().PadProfileBlagged( sPadNo ) );

	return 1;
}

// PadProfileOnline
static S32 PadProfileOnline( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "PadProfileOnline( padNo ) - incorrect arguments" );
		return 0;
	}

	S32 sPadNo = (S32)lua_tonumber( pState, 1 );

	lua_pushboolean( pState, C_ProfileInterface::Instance().PadProfileOnline( sPadNo ) );

	return 1;
}

// PadProfileOffline
static S32 PadProfileOffline( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "PadProfileOffline( padNo ) - incorrect arguments" );
		return 0;
	}

	S32 sPadNo = (S32)lua_tonumber( pState, 1 );

	lua_pushboolean( pState, C_ProfileInterface::Instance().PadProfileOffline( sPadNo ) );

	return 1;
}

// SetPrimaryPad
static S32 SetPrimaryPad( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "SetPrimaryPadNo( padNo ) - incorrect arguments" );
		return 0;
	}

	SysProfile::C_Manager::Instance().SetPrimaryPadNo( (S32)lua_tonumber( pState, 1 ) );

	return 0;
}

// GetPrimaryPad
static S32 GetPrimaryPad( lua_State* pState )
{
	lua_pushnumber( pState, SysProfile::C_Manager::Instance().GetPrimaryPadNo() );
	return 1;
}

// Setup
static S32 Setup( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "Setup( padNo ) - incorrect arguments" );
		return 0;
	}

	S32 sPadNo = (S32)lua_tonumber( pState, 1 );

	// do we need to blag this profile?
	bool bIsBlagged = ( ( lua_type( pState, 2 ) == LUA_TBOOLEAN ) && ( lua_toboolean( pState, 2 ) != 0 ) );

	// set as primary profile if not already set
	if ( SysProfile::C_Manager::Instance().GetPrimaryPadNo() == -1 )
		SysProfile::C_Manager::Instance().SetPrimaryPadNo( sPadNo );

	if ( !bIsBlagged )
	{
		// make sure we're up-to-date
		SysProfile::C_Manager::Instance().GetProfile( sPadNo, C_ProfileInterface::Instance().GetPadProfile( sPadNo ) );
	}
	
	if ( bIsBlagged )
	{
		SysProfile::FullProfile& padProfile = C_ProfileInterface::Instance().GetPadProfile( sPadNo );

		// the blagged profile's name
		C_WideString< PROFILE_MAX_NAME_LENGTH > buff;
		buff.Format( C_TextStringID( "PRO_BLAGGED_NAME" ).String(), sPadNo + 1 );

		// create a blagged profile
		SysProfile::C_Manager::Instance().CreateBlaggedProfile( sPadNo, buff, padProfile );
	}

	return 0;
}

// ForceProfileUpdate
static S32 ForceProfileUpdate( lua_State* pState )
{
	C_ProfileInterface::Instance().ForceProfileUpdate();
	return 0;
}

// StoreDeviceId
static S32 StoreDeviceId( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "StoreDeviceId( padNo ) - incorrect arguments" );
		return 0;
	}


	return 0;
}

// StartAsyncLoad
static S32 StartAsyncLoad( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "StartAsyncLoad( pad ) - incorrect arguments" );
		lua_pushboolean( pState, false );
		return 1;
	}

	const S32 sPadNo = (S32)lua_tonumber( pState, 1 );

	// start the load
	lua_pushboolean( pState, C_SaveSystem::Instance().StartAsyncLoad( sPadNo ) );

	return 1;
}

// ContinueAsyncLoad
static S32 ContinueAsyncLoad( lua_State* pState )
{
	if ( C_SaveSystem::Instance().ContinueAsyncLoad() )
	{
		// we're finished
		lua_pushboolean( pState, true );
		lua_pushnumber( pState, C_SaveSystem::Instance().GetLoadErrorCode() );
	}
	else
	{
		lua_pushboolean( pState, false );
		lua_pushnil( pState );
	}

	return 2;
}

// StartAsyncSave
static S32 StartAsyncSave( lua_State* pState )
{  
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "StartAsyncSave( pad ) - incorrect arguments" );
		lua_pushboolean( pState, false );
		return 1;
	}

	const S32 sPadNo = (S32)lua_tonumber( pState, 1 );

	// start the save
	lua_pushboolean( pState, C_SaveSystem::Instance().StartAsyncSave( sPadNo ) );

	return 1;
}

// ContinueAsyncSave
static S32 ContinueAsyncSave( lua_State* pState )
{
	if ( C_SaveSystem::Instance().ContinueAsyncSave() )
	{
		// we're finished
		lua_pushboolean( pState, true );
		lua_pushnumber( pState, C_SaveSystem::Instance().GetSaveErrorCode() );
	}
	else
	{
		lua_pushboolean( pState, false );
		lua_pushnil( pState );
	}

	return 2;
}

// GetCurrentSaveSize
static S32 GetCurrentSaveSize( lua_State* pState )
{
	lua_pushnumber( pState, C_SaveSystem::Instance().GetCurrentSaveSize() );
	return 1;
}

// StartAsyncDelete
static S32 StartAsyncDelete( lua_State* pState )
{  
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "StartAsyncDelete( pad ) - incorrect arguments" );
		lua_pushboolean( pState, false );
		return 1;
	}

	const S32 sPadNo = (S32)lua_tonumber( pState, 1 );

	// start the delete
#ifdef PLATFORM_PS3
	// delete from a list instead?
	bool bDeleteFromList = ( lua_type( pState, 2 ) == LUA_TBOOLEAN ) ? ( lua_toboolean( pState, 2 ) != 0 ) : false;
	lua_pushboolean( pState, C_SaveSystem::Instance().StartAsyncDelete( sPadNo, bDeleteFromList ) );
#else
	lua_pushboolean( pState, C_SaveSystem::Instance().StartAsyncDelete( sPadNo ) );
#endif	

	return 1;
}

// ContinueAsyncDelete
static S32 ContinueAsyncDelete( lua_State* pState )
{
	if ( C_SaveSystem::Instance().ContinueAsyncDelete() )
	{
		// we're finished
		lua_pushboolean( pState, true );
		lua_pushnumber( pState, C_SaveSystem::Instance().GetDeleteErrorCode() );
	}
	else
	{
		lua_pushboolean( pState, false );
		lua_pushnil( pState );
	}

	return 2;
}

// GetEnumerationCount
static S32 GetEnumerationCount( lua_State* pState )
{
	lua_pushnumber( pState, C_SaveSystem::Instance().GetEnumerationCount() );
	return 1;
}

// IsValidEnumerationFileType
static S32 IsValidEnumerationFileType( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "IsValidEnumerationFileType( index ) - incorrect arguments" );
		lua_pushboolean( pState, false );
		return 1;
	}

	lua_pushboolean( pState, C_SaveSystem::Instance().IsValidEnumerationFileType( (S32)lua_tonumber( pState, 1 ) - 1 ) );
	return 1;
}

// SetGameInviteMode
static S32 SetGameInviteMode( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "SetGameInviteMode( padNo ) - incorrect arguments" );
		return 0;
	}

	C_ProfileInterface::Instance().AcceptGameInviteMode( (E_AcceptGameInviteMode)(S32)lua_tonumber( pState, 1 ) );

	return 0;
}

// SetFriendsActive
static S32 SetFriendsActive( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TBOOLEAN )
	{
		g_pUILua->StackDump( pState, "SetFriendsActive( active ) - incorrect arguments" );
		return 0;
	}

	C_UIFriends::Instance().Active( lua_toboolean( pState, 1 ) != 0 );

	return 0;
}

// IsFriendsEnabled
static S32 IsFriendsEnabled( lua_State* pState )
{
	lua_pushboolean( pState, C_UIFriends::Instance().Active() );
	return 1;
}

// IsFriendsDisplayed
static S32 IsFriendsDisplayed( lua_State* pState )
{
	lua_pushboolean( pState, C_UIFriends::Instance().Displayed() );
	return 1;
}

// CloseFriends
static S32 CloseFriends( lua_State* pState )
{
	C_UIFriends::Instance().Cancel();
	return 0;
}

// AllowAllPadInput
static S32 AllowAllPadInput( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TBOOLEAN )
	{
		g_pUILua->StackDump( pState, "AllowAllPadInput( bool ) - incorrect arguments" );
		return 0;
	}

	C_ProfileInterface::Instance().AllowAllPadInput( lua_toboolean( pState, 1 ) != 0 );

	return 0;
}

// LockToPad
static S32 LockToPad( lua_State* pState )
{
	if ( lua_type( pState, 1 ) == LUA_TNIL )
	{
		// reset
		C_ProfileInterface::Instance().SetLockToPad();
	}
	else if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "LockToPad( nil || padNo ) - incorrect arguments" );
		return 0;
	}

	// else lock to a specific pad
	C_ProfileInterface::Instance().SetLockToPad( (S32)lua_tonumber( pState, 1 ) );

	return 0;
}

// GuideActive
static S32 GuideActive( lua_State* pState )
{
	lua_pushboolean( pState, SysProfile::C_Manager::Instance().ShowingSystemOverlay() );
	return 1;
}

#if defined ( PLATFORM_PC )

// [Blur2PC] Default profile name. Retail always used "Player". We read the name from a text file called "Driver"
// next to the exe (or, if the game folder is read-only, in %APPDATA%\Bizarre Creations\Blur). If neither exists
// we ask the user once with a small dialog and save the answer there. Cancelling gives "Player" for this run.
// Win32 only, so it behaves the same under Wine/Proton. No network access, so it works offline and on LAN.

// SetDemonwareAuthenticatedPlayerData() asserts strlen( name ) < SYSTEM_PROFILE_NAME_LENGTH - 1.
static const int kDefaultNameMaxChars = SYSTEM_PROFILE_NAME_LENGTH - 2;

// Profile names are narrow chars, so keep printable ASCII only (anything else is dropped, which also skips a
// UTF-8 byte order mark), trim leading and trailing spaces, stop at the first line break and truncate.
// pOut must hold kDefaultNameMaxChars + 1 chars. Returns false if nothing usable is left.
static bool CleanDefaultName( const char* pRaw, char* pOut )
{
	int len = 0;
	for ( ; *pRaw && *pRaw != '\r' && *pRaw != '\n' && len < kDefaultNameMaxChars; ++pRaw )
	{
		const unsigned char c = (unsigned char)*pRaw;
		if ( c < 0x20 || c > 0x7E )
			continue;
		if ( len == 0 && c == ' ' )
			continue;
		pOut[len++] = (char)c;
	}

	while ( len > 0 && pOut[len - 1] == ' ' )
		--len;

	pOut[len] = 0;
	return len > 0;
}

// Locations of the Driver file, in lookup order: beside the exe, then the save-data folder.
static bool GetDriverPath( int location, wchar_t ( &path )[MAX_PATH] )
{
	if ( location == 0 )
	{
		const DWORD length = GetModuleFileNameW( NULL, path, MAX_PATH );
		if ( !length || length >= MAX_PATH )
			return false;

		wchar_t* pSlash = wcsrchr( path, L'\\' );
		if ( !pSlash )
			return false;

		*pSlash = 0;
		return wcscat_s( path, L"\\Driver" ) == 0;
	}

	const DWORD length = GetEnvironmentVariableW( L"APPDATA", path, MAX_PATH );
	if ( !length || length >= MAX_PATH )
		return false;

	return wcscat_s( path, L"\\Bizarre Creations\\Blur\\Driver" ) == 0;
}

static bool ReadDriverName( char* pOut )
{
	for ( int location = 0; location < 2; ++location )
	{
		wchar_t path[MAX_PATH];
		if ( !GetDriverPath( location, path ) )
			continue;

		HANDLE hFile = CreateFileW( path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
		if ( hFile == INVALID_HANDLE_VALUE )
			continue;

		char raw[128];
		DWORD bytesRead = 0;
		const BOOL ok = ReadFile( hFile, raw, sizeof( raw ) - 1, &bytesRead, NULL );
		CloseHandle( hFile );

		if ( !ok )
			continue;

		raw[bytesRead] = 0;
		if ( CleanDefaultName( raw, pOut ) )
			return true;
	}

	return false;
}

static bool WriteDriverName( const char* pName )
{
	for ( int location = 0; location < 2; ++location )
	{
		wchar_t path[MAX_PATH];
		if ( !GetDriverPath( location, path ) )
			continue;

		HANDLE hFile = CreateFileW( path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
		if ( hFile == INVALID_HANDLE_VALUE )
			continue;

		char text[kDefaultNameMaxChars + 3];
		const int textLen = sprintf_s( text, "%s\r\n", pName );
		DWORD written = 0;
		const BOOL ok = textLen > 0 && WriteFile( hFile, text, (DWORD)textLen, &written, NULL ) && written == (DWORD)textLen;
		CloseHandle( hFile );

		if ( ok )
			return true;
	}

	return false;
}

// ---- name prompt: a small modal window built in code (no resource file needed) ----

enum { NAME_PROMPT_EDIT = 101 };

struct NamePrompt
{
	char	name[kDefaultNameMaxChars + 1];
	bool	accepted;
	bool	finished;
	HWND	hEdit;
};

static LRESULT CALLBACK NamePromptProc( HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam )
{
	NamePrompt* pPrompt = (NamePrompt*)GetWindowLongPtrW( hWnd, GWLP_USERDATA );

	switch ( msg )
	{
	case WM_NCCREATE:
		SetWindowLongPtrW( hWnd, GWLP_USERDATA, (LONG_PTR)( (CREATESTRUCTW*)lParam )->lpCreateParams );
		break;

	case WM_CREATE:
	{
		const HFONT hFont = (HFONT)GetStockObject( DEFAULT_GUI_FONT );
		const HINSTANCE hInst = GetModuleHandleW( NULL );
		HWND hLabel = CreateWindowExW( 0, L"STATIC", L"Enter the player name to use in Blur (up to 15 letters, numbers or symbols, no accents):",
			WS_CHILD | WS_VISIBLE, 12, 12, 356, 32, hWnd, NULL, hInst, NULL );
		HWND hEdit = CreateWindowExW( WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
			12, 50, 356, 24, hWnd, (HMENU)(INT_PTR)NAME_PROMPT_EDIT, hInst, NULL );
		HWND hOk = CreateWindowExW( 0, L"BUTTON", L"OK", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
			208, 86, 78, 26, hWnd, (HMENU)(INT_PTR)IDOK, hInst, NULL );
		HWND hCancel = CreateWindowExW( 0, L"BUTTON", L"Cancel", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
			290, 86, 78, 26, hWnd, (HMENU)(INT_PTR)IDCANCEL, hInst, NULL );

		SendMessageW( hLabel, WM_SETFONT, (WPARAM)hFont, TRUE );
		SendMessageW( hEdit, WM_SETFONT, (WPARAM)hFont, TRUE );
		SendMessageW( hOk, WM_SETFONT, (WPARAM)hFont, TRUE );
		SendMessageW( hCancel, WM_SETFONT, (WPARAM)hFont, TRUE );
		SendMessageW( hEdit, EM_SETLIMITTEXT, kDefaultNameMaxChars, 0 );

		if ( pPrompt )
			pPrompt->hEdit = hEdit;
		return 0;
	}

	case WM_COMMAND:
		if ( LOWORD( wParam ) == IDOK && pPrompt )
		{
			char typed[64] = "";
			GetWindowTextA( pPrompt->hEdit, typed, sizeof( typed ) );
			if ( CleanDefaultName( typed, pPrompt->name ) )
			{
				pPrompt->accepted = true;
				DestroyWindow( hWnd );
			}
			else
			{
				MessageBoxW( hWnd, L"Please type a name using letters, numbers or symbols (no accents).", L"Blur", MB_OK | MB_ICONINFORMATION );
				SetFocus( pPrompt->hEdit );
			}
			return 0;
		}
		if ( LOWORD( wParam ) == IDCANCEL )
		{
			DestroyWindow( hWnd );
			return 0;
		}
		break;

	case WM_CLOSE:
		DestroyWindow( hWnd );
		return 0;

	case WM_DESTROY:
		if ( pPrompt )
			pPrompt->finished = true;
		return 0;
	}

	return DefWindowProcW( hWnd, msg, wParam, lParam );
}

// Returns true and fills pOut if the user entered a name.
static bool PromptForName( char* pOut )
{
	const wchar_t* kClass = L"BlurNamePrompt";

	WNDCLASSEXW wc = {};
	wc.cbSize = sizeof( wc );
	wc.lpfnWndProc = NamePromptProc;
	wc.hInstance = GetModuleHandleW( NULL );
	wc.hCursor = LoadCursorW( NULL, (LPCWSTR)IDC_ARROW );
	wc.hbrBackground = (HBRUSH)( COLOR_BTNFACE + 1 );
	wc.lpszClassName = kClass;
	if ( !RegisterClassExW( &wc ) )
		return false;

	NamePrompt prompt = {};

	// client area 380 x 124
	RECT rc = { 0, 0, 380, 124 };
	const DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
	const DWORD exStyle = WS_EX_TOPMOST | WS_EX_DLGMODALFRAME | WS_EX_CONTROLPARENT;
	AdjustWindowRectEx( &rc, style, FALSE, exStyle );
	const int width = rc.right - rc.left;
	const int height = rc.bottom - rc.top;
	const int x = ( GetSystemMetrics( SM_CXSCREEN ) - width ) / 2;
	const int y = ( GetSystemMetrics( SM_CYSCREEN ) - height ) / 2;

	HWND hWnd = CreateWindowExW( exStyle, kClass, L"Blur - Player name", style, x, y, width, height,
		NULL, NULL, wc.hInstance, &prompt );
	if ( !hWnd )
	{
		UnregisterClassW( kClass, wc.hInstance );
		return false;
	}

	ShowWindow( hWnd, SW_SHOW );
	SetForegroundWindow( hWnd );
	SetFocus( prompt.hEdit );

	MSG msg;
	while ( !prompt.finished )
	{
		const BOOL got = GetMessageW( &msg, NULL, 0, 0 );
		if ( got == 0 )
		{
			PostQuitMessage( (int)msg.wParam );	// the game is quitting; pass it on
			DestroyWindow( hWnd );
			break;
		}
		if ( got < 0 )
			break;

		if ( msg.message == WM_KEYDOWN && ( msg.wParam == VK_RETURN || msg.wParam == VK_ESCAPE ) && ( msg.hwnd == hWnd || IsChild( hWnd, msg.hwnd ) ) )
		{
			SendMessageW( hWnd, WM_COMMAND, msg.wParam == VK_RETURN ? IDOK : IDCANCEL, 0 );
			continue;
		}

		if ( !IsDialogMessageW( hWnd, &msg ) )
		{
			TranslateMessage( &msg );
			DispatchMessageW( &msg );
		}
	}

	UnregisterClassW( kClass, wc.hInstance );

	if ( !prompt.accepted )
		return false;

	strcpy_s( pOut, kDefaultNameMaxChars + 1, prompt.name );
	return true;
}

#endif	// PLATFORM_PC

// pc only - need to inform profile manager what we wish our profile to be named.
// this just defaults the name until either a save game is loaded or we get the username/password
// from the user so we can authenticate against demonware
static S32 SetDefaultUserName(lua_State* pState)
{
#if defined ( PLATFORM_PC )
	// [Blur2PC] Name from the Driver file; asked for once if there is none. Called on every disconnect, so
	// remember the result and never prompt twice in one run (a cancelled prompt stays "Player" until next launch).
	static char s_name[kDefaultNameMaxChars + 1];
	static bool s_haveName = false;
	static bool s_prompted = false;

	if ( !s_haveName )
		s_haveName = ReadDriverName( s_name );

	if ( !s_haveName && !s_prompted )
	{
		s_prompted = true;
		if ( PromptForName( s_name ) )
		{
			s_haveName = true;
			WriteDriverName( s_name );	// if this fails the name still applies for this run
		}
	}

	// all demonware usernames are in chars..
	SysProfile::C_Manager::Instance().SetDemonwareAuthenticatedPlayerData( s_haveName ? s_name : "Player" );
#endif
	return 0;
}

// This is safe to call for all platforms but it should only run on the PS3 as its handled by the sign in/sign out message
// on the xbox.
static S32 GetPrimaryProfilePicture( lua_State* pState )
{
#ifdef PLATFORM_PS3
	// Check we have created the picture manager
	I_GamerPictureManager* pGamerPictureManager = C_ProfileInterface::Instance().GamerPictureManager();
	if ( !pGamerPictureManager )
		return 0;

	pGamerPictureManager->GetLocalPicture( SysProfile::C_Manager::Instance().GetPrimaryPadNo() );
#endif
	return 0;
}

static S32 GetRemoteGamerPictureMap( lua_State* pState )
{
	lua_newtable( pState );

	// Check we have created the picture manager
	I_GamerPictureManager* pGamerPictureManager = C_ProfileInterface::Instance().GamerPictureManager();

	// Create a map to index
	for ( S32 i = 0; i < pGamerPictureManager->TotalSize(); i++ )
	{
		const C_GamerPicture* pPicture = pGamerPictureManager->RemoteSlot( i );

		if ( pPicture && !pPicture->Free() )
		{
			lua_pushnumber( pState, i );
			lua_rawseti( pState, -2, pPicture->Ref() );
		}
	}

	return 1;
}

// ClearRemotePictureByRef
static S32 ClearRemotePictureByRef( lua_State* pState )
{
	if ( lua_type( pState, 1 ) != LUA_TNUMBER )
	{
		g_pUILua->StackDump( pState, "ClearRemotePictureByRef( ref ) - incorrect arguments" );
		return 0;
	}

	if ( !C_ProfileInterface::Instance().GamerPictureManager() )
		return 0;

	C_ProfileInterface::Instance().GamerPictureManager()->ClearRemotePicture( (S32)lua_tonumber( pState, 1 ) );

	return 0;
}

// FlushRemotePictures
static S32 FlushRemotePictures( lua_State* pState )
{
	if ( !C_ProfileInterface::Instance().GamerPictureManager() )
		return 0;

	C_ProfileInterface::Instance().GamerPictureManager()->Flush();

	return 0;
}

// the library
static const luaL_reg profile_lib[] = 
{
	// debug
	{ "ShowStates",					ShowStates },

	// pad profiles
	{ "Flush",						Flush },
	{ "AllowProfileChanges",		AllowProfileChanges },
	{ "ActOnProfileChanges",		ActOnProfileChanges },
	{ "ClearProfile",				ClearProfile },
	{ "ReadPadProfile",				ReadPadProfile },
	{ "PadProfileActive",			PadProfileActive },
	{ "PadProfileSignedIn",			PadProfileSignedIn },
	{ "PadProfileBlagged",			PadProfileBlagged },
	{ "PadProfileOnline",			PadProfileOnline },
	{ "PadProfileOffline",			PadProfileOffline },
	{ "SetPrimaryPad",				SetPrimaryPad },
	{ "GetPrimaryPad",				GetPrimaryPad },
	{ "Setup",						Setup },
	{ "ForceProfileUpdate",			ForceProfileUpdate },

	// saving/loading/enumerating
	{ "StoreDeviceId",				StoreDeviceId },
	{ "StartAsyncLoad",				StartAsyncLoad },
	{ "ContinueAsyncLoad",			ContinueAsyncLoad },
	{ "StartAsyncSave",				StartAsyncSave },
	{ "ContinueAsyncSave",			ContinueAsyncSave },
	{ "GetCurrentSaveSize",			GetCurrentSaveSize },
	{ "StartAsyncDelete",			StartAsyncDelete },
	{ "ContinueAsyncDelete",		ContinueAsyncDelete },
	{ "GetEnumerationCount",		GetEnumerationCount },
	{ "IsValidEnumerationFileType",	IsValidEnumerationFileType },

	// invites
	{ "SetGameInviteMode",			SetGameInviteMode },

	// friends
	{ "SetFriendsActive",			SetFriendsActive },
	{ "IsFriendsEnabled",			IsFriendsEnabled },
	{ "IsFriendsDisplayed",			IsFriendsDisplayed },
	{ "CloseFriends",				CloseFriends },


	// misc
	{ "AllowAllPadInput",			AllowAllPadInput },
	{ "LockToPad",					LockToPad },
	{ "GuideActive",				GuideActive },
	{ "SetDefaultUserName",			SetDefaultUserName},

	// gamerpics
	{ "GetPrimaryProfilePicture",	GetPrimaryProfilePicture },
	{ "GetRemoteGamerPictureMap",	GetRemoteGamerPictureMap },
	{ "ClearRemotePictureByRef",	ClearRemotePictureByRef },
	{ "FlushRemotePictures",		FlushRemotePictures },

	// end of list
	{ NULL, NULL }
};

LUALIB_API int luaopen_profile( lua_State* pState )
{
	luaL_openlib( pState, "Profile", profile_lib, 0 );
	return 1;
}

}; // namespace UI

#ifdef CFG_ALLOW_OPTIMIZE_OFF_UI
#pragma optimize("", on)
#endif
