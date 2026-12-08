#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include <windows.h>

#define FRAMERATE 0.125f
#define SCANRATE 0.75f

struct Configurations {
	int user_selection;
	
	int width;
	int height;
	int scale;
};

struct Keystates {
	bool up_key_pressed;
	bool down_key_pressed;
	bool left_key_pressed;
	bool right_key_pressed;
	bool space_key_pressed;
};

struct Timer {
	float t_old;
	float t_new;
};

void update_config_display( struct Configurations *config, struct Timer *timer ) {
	timer->t_new = (float)( clock() ) / (float)( CLOCKS_PER_SEC );

	if( (timer->t_new - timer->t_old) > FRAMERATE ) {
		timer->t_old = timer->t_new;
		
		printf( "\e[H" );

		printf( "\e[93m[up]\e[97m/\e[93m[down]\e[97m to select parameter\n" );
		printf( "\e[93m[left]\e[97m/\e[93m[right]\e[97m to change selected parameter\n" );
		printf( "\e[93m[space]\e[97m to start game\n" );

		printf( "  columns: %d\n", config->width );
		printf( "  rows: %d\n", config->height );
		printf( "  scale: %d\n", config->scale );

		printf( "\e[%dH>", config->user_selection +4 );
			
	}
}

void update_configs( struct Keystates *keys, struct Configurations *config, struct Timer *timer ) {
	timer->t_new = (float)( clock() ) / (float)( CLOCKS_PER_SEC );

	if( (timer->t_new - timer->t_old) > SCANRATE ) {
		timer->t_old = timer->t_new;

		if( keys->up_key_pressed ) {
			if( config->user_selection > 0 ) { config->user_selection--; }
			keys->up_key_pressed = 0;
		}

		if( keys->down_key_pressed ) {
			if( config->user_selection < 2 ) { config->user_selection++; }
			keys->down_key_pressed = 0;
		}
	}
}

int main() {
	struct Configurations game_config = { 0, 15, 15, 7 };
	struct Keystates keys = { false, false, false, false, false };
	struct Timer display_timer = { 0.0, 0.0 };
	struct Timer update_timer = { 0.0, 0.0 };
	
	while( 1 ) {
		update_config_display( &game_config, &display_timer );
		
		update_configs( &keys, &game_config, &update_timer );
		
		if (GetAsyncKeyState( VK_UP    ) & 0x8000) { keys.up_key_pressed = 1; }
		if (GetAsyncKeyState( VK_DOWN  ) & 0x8000) { keys.down_key_pressed = 1; }
		if (GetAsyncKeyState( VK_LEFT  ) & 0x8000) { keys.left_key_pressed = 1; }
		if (GetAsyncKeyState( VK_RIGHT ) & 0x8000) { keys.right_key_pressed = 1; }
		if (GetAsyncKeyState( VK_SPACE ) & 0x8000) { keys.space_key_pressed = 1; }
		
		Sleep(1);
	}
	return 0;
}
