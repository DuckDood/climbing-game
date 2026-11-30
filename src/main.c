#include <SDL3/SDL_render.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_main.h>
#include <SDL3/SDL.h>

#include <physics.h>

#ifndef M_PI
#define M_PI 3.141592653589793238462643
#endif

#ifndef DEV
#define DEV 1
#endif

typedef struct {
	vec2 pos;
	float radius;
	int big;
} hold;

hold hold_data[] = {
{{-0.010664, 0.022318}, 0.100000, 0},
{{0.420182, -0.971315}, 0.100000, 0},
{{0.954141, -1.750586}, 0.100000, 0},
{{2.003841, -1.869740}, 0.100000, 1},
{{2.018105, -3.907725}, 0.100000, 0},
{{1.347604, -4.510024}, 0.100000, 0},
{{0.432292, -4.875962}, 0.100000, 0},
{{-0.359338, -5.574178}, 0.100000, 0},
{{-0.046280, -6.579089}, 0.100000, 0},
{{-0.584170, -7.061175}, 0.100000, 1},
{{1.397601, -7.379926}, 0.100000, 0},
{{1.916887, -7.838458}, 0.100000, 0},
{{2.613121, -8.577900}, 0.100000, 0},
{{2.758025, -9.534021}, 0.100000, 1},
{{4.755803, -11.844831}, 0.100000, 0},
};
int hold_data_count = 15;

struct appstate {
	SDL_Window *window;
	SDL_Renderer *renderer;

	/*float robot_pos_x;
	float robot_pos_y;

	float robot_prev_x;
	float robot_prev_y;*/

	ball_2d robot;

	ball_2d arm_end;
	vec2 arm_lock_pos;
	float cam_x;
	float cam_y;

	float arm_len;

	//float arm_angle;
	//float arm_angle_vel;

	//float arm_end_x;
	//float arm_end_y;
	
	SDL_Texture *robot_sprite;

	SDL_Texture *armopen_sprite;
	SDL_Texture *armclose_sprite;

	SDL_Texture *arrow_sprite;

	SDL_Texture *hold_sprite;

	SDL_Texture *pixel_buffer;

	SDL_Texture *dirt_sprite;


	SDL_Texture *tutorial_hop_text;
	SDL_Texture *tutorial_swing_text;
	SDL_Texture *tutorial_retract_text;
	SDL_Texture *tutorial_grab_text;

	SDL_Texture *win_text;

	int width;
	int height;

	float scale;

	hold *holds;
	int hold_count;
	

	bool big_hold;
};

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
	*appstate = calloc(1, sizeof(struct appstate));
	if(*appstate == NULL) {
		fprintf(stderr, "Failed to allocate memory for app\n");
		goto exit;
	}
	struct appstate *state = *appstate;
	
	if(!SDL_Init(SDL_INIT_VIDEO)) {
		fprintf(stderr, "Failed to init SDL3: %s\n", SDL_GetError());
	}

	if(!SDL_CreateWindowAndRenderer("climbing", 800, 600, 0, &state->window, &state->renderer)) {
		goto exit;
	}

	state->holds = malloc(sizeof(hold_data));

	state->robot_sprite = SDL_CreateTextureFromSurface(state->renderer, SDL_LoadPNG("resources/robot.png"));
	SDL_SetTextureScaleMode(state->robot_sprite, SDL_SCALEMODE_PIXELART);
	
	state->armopen_sprite = SDL_CreateTextureFromSurface(state->renderer, SDL_LoadPNG("resources/armopen.png"));
	SDL_SetTextureScaleMode(state->armopen_sprite, SDL_SCALEMODE_PIXELART);

	state->armclose_sprite = SDL_CreateTextureFromSurface(state->renderer, SDL_LoadPNG("resources/armclose.png"));
	SDL_SetTextureScaleMode(state->armclose_sprite, SDL_SCALEMODE_PIXELART);

	state->hold_sprite = SDL_CreateTextureFromSurface(state->renderer, SDL_LoadPNG("resources/hold.png"));
	SDL_SetTextureScaleMode(state->hold_sprite, SDL_SCALEMODE_PIXELART);

	state->dirt_sprite = SDL_CreateTextureFromSurface(state->renderer, SDL_LoadPNG("resources/dirt.png"));
	SDL_SetTextureScaleMode(state->dirt_sprite, SDL_SCALEMODE_PIXELART);


	state->tutorial_hop_text = SDL_CreateTextureFromSurface(state->renderer, SDL_LoadPNG("resources/hoptext.png"));
	SDL_SetTextureScaleMode(state->tutorial_hop_text, SDL_SCALEMODE_PIXELART);

	state->tutorial_swing_text = SDL_CreateTextureFromSurface(state->renderer, SDL_LoadPNG("resources/swingtext.png"));
	SDL_SetTextureScaleMode(state->tutorial_swing_text, SDL_SCALEMODE_PIXELART);

	state->tutorial_retract_text = SDL_CreateTextureFromSurface(state->renderer, SDL_LoadPNG("resources/retracttext.png"));
	SDL_SetTextureScaleMode(state->tutorial_retract_text, SDL_SCALEMODE_PIXELART);

	state->tutorial_grab_text = SDL_CreateTextureFromSurface(state->renderer, SDL_LoadPNG("resources/grabtext.png"));
	SDL_SetTextureScaleMode(state->tutorial_grab_text, SDL_SCALEMODE_PIXELART);


	state->win_text = SDL_CreateTextureFromSurface(state->renderer, SDL_LoadPNG("resources/edittext.png"));
	SDL_SetTextureScaleMode(state->win_text, SDL_SCALEMODE_PIXELART);




	state->pixel_buffer = SDL_CreateTexture(state->renderer, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_TARGET, 320, 240);
	SDL_SetTextureScaleMode(state->pixel_buffer, SDL_SCALEMODE_NEAREST);

	state->arrow_sprite = SDL_CreateTexture(state->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, 11, 11);
	SDL_SetTextureScaleMode(state->arrow_sprite, SDL_SCALEMODE_NEAREST);
	SDL_SetRenderTarget(state->renderer, state->arrow_sprite);
	SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, 0);
	SDL_RenderClear(state->renderer);
	SDL_SetRenderDrawColor(state->renderer, 255, 255, 255, 255);
	SDL_RenderLine(state->renderer, 0, 5, 5, 0);
	SDL_RenderLine(state->renderer, 0, 6, 5, 1);
	SDL_RenderLine(state->renderer, 0, 7, 5, 2);

	SDL_RenderLine(state->renderer, 5, 0, 10, 5);
	SDL_RenderLine(state->renderer, 5, 1, 10, 6);
	SDL_RenderLine(state->renderer, 5, 2, 10, 7);
	//SDL_RenderLine(state->renderer, 5, 30, 10, 25);

	SDL_SetRenderVSync(state->renderer, 1);

	SDL_GetWindowSize(state->window, &state->width, &state->height);
	//state->width = state->window;
	//state->height = 600;

	state->robot.mass = 1;
	state->robot.position = (vec2){0};
	state->robot.velocity = (vec2){0};
	state->robot.radius = 0.2;

	state->arm_end.mass = 0.00001;
	state->arm_end.position = (vec2){0, 1};
	state->arm_end.velocity = (vec2){0};
	state->arm_end.radius = 0.1;

	state->arm_len = 0.5;

	state->scale = 1;
	state->big_hold = false;

	memcpy(state->holds, hold_data, sizeof(hold_data));
	state->hold_count = hold_data_count;

	return SDL_APP_CONTINUE;


exit:

	fflush(stderr);
	return SDL_APP_FAILURE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
	if(appstate == NULL) goto exit_now;
	struct appstate *state = appstate;

#if DEV == 1
	printf("\nhold hold_data[] = {\n");
	for(int i = 0; i < state->hold_count; ++i) {
		printf("{{%f, %f}, %f, %i},\n", state->holds[i].pos.x, state->holds[i].pos.y, state->holds[i].radius, state->holds[i].big);
	}
	printf("};\nint hold_data_count = %i;", state->hold_count);
#endif

	SDL_DestroyRenderer(state->renderer);
	SDL_DestroyWindow(state->window);


	free(state->holds);
	free(appstate);

exit_now:
	SDL_Quit();
}


#if DEV == 1
int placement_mode = false;
float cam_x_placement = 0;
float cam_y_placement = 0;
float scale_placement = 1;

int has_selected_hold = false;
hold *selected_hold = NULL;
#endif


SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
	struct appstate *state = appstate;
	switch(event->type) {
		case SDL_EVENT_QUIT:
			return SDL_APP_SUCCESS;
			break;
		case SDL_EVENT_KEY_DOWN:
#if DEV == 1
			switch(event->key.key) {
				case SDLK_P:
				placement_mode = !placement_mode;
					
				break;
			}
#endif
			break;
		case SDL_EVENT_MOUSE_BUTTON_DOWN:
#if DEV == 1
			if(event->button.button == SDL_BUTTON_LEFT) {
			if(placement_mode) {
				state->hold_count++;
				state->holds = realloc(state->holds, state->hold_count * sizeof(hold));
				float mouse_x;
				float mouse_y;

				SDL_MouseButtonFlags mouse_flags = SDL_GetMouseState(&mouse_x, &mouse_y);

				state->holds[state->hold_count - 1].pos.x = (mouse_x / state->width * 2 - 1) / ((float)state->height / state->width) / state->scale + state->cam_x; 
				state->holds[state->hold_count - 1].pos.y = (mouse_y / state->height * 2 - 1) / state->scale + state->cam_y; 
				state->holds[state->hold_count - 1].radius = 0.1;
				const _Bool *kbd_state = SDL_GetKeyboardState(NULL);
				state->holds[state->hold_count - 1].big = kbd_state[SDL_SCANCODE_LSHIFT];
			}
			}
#endif
			break;
		case SDL_EVENT_MOUSE_WHEEL:
#if DEV == 1
			if(placement_mode) {
				scale_placement += event->wheel.y / 10;
			}
			if(scale_placement < 0.15) scale_placement = 0.15;
#endif
			break;
	}


	return SDL_APP_CONTINUE;
}

#define TO_SCREENSPACE(x, y, z, w) ((((x - y)*state->scale*w) * 0.5 + 0.5) * z)
#define WIDTH_TO_SCREENSPACE(s, w, a) (s * state->scale * w * a)

// no clue i just wrote stuff without thinking
float hash(int seed) {
	seed *= seed * 23095238 + seed *37234234282;
	seed += 358292342342;
	seed ^= (seed ^ 384092380809) ^ seed;
	seed *= (seed + 2934902384);
	unsigned int useed = labs((long)seed);
	return (double)useed / (double)4294967295. * 2;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
	struct appstate *state = appstate;

	SDL_GetWindowSize(state->window, &state->width, &state->height);


	float mouse_x;
	float mouse_y;

	SDL_MouseButtonFlags mouse_flags = SDL_GetMouseState(&mouse_x, &mouse_y);
	int mouse_down = SDL_BUTTON_LMASK & mouse_flags;
	int grabbed = 0;

	int closest_index = 0;
	float closest_dist = INFINITY;
	bool intersect = 0;
	//state->scale = state->scale * 0.99 + 1/(fabs(state->robot.position.y) + 1) * 0.01;
	//state->scale = state->scale * 0.99 + 0.01 * exp(-v2_magnitude(state->robot.velocity) / 10);
	state->scale = state->scale * 0.97  + (1 + -0.4 * state->big_hold) * 0.03;

	for(int i = 0; i < state->hold_count; ++i) {

		float distance = v2_magnitude(v2_sub(state->holds[i].pos, state->arm_end.position));
		if(distance < closest_dist) {
			closest_dist = distance;
			closest_index = i;
		}
		if(distance < state->holds[i].radius) {
			intersect = 1;
		}
	}
	grabbed = intersect && mouse_down;
	state->big_hold = false;
	if(state->holds[closest_index].big && grabbed) {
		state->big_hold = true;
	}

	if(grabbed) {
		state->cam_y = state->cam_y * 0.95 + ((-0.75 * state->big_hold + state->arm_end.position.y) * 0.05);
		state->cam_x = state->cam_x * 0.95 + state->arm_end.position.x * 0.05;
	} else { 
		state->cam_y = state->cam_y * 0.9 + state->robot.position.y * 0.1;
		state->cam_x = state->cam_x * 0.95 + state->robot.position.x * 0.05;
	}

	const _Bool *kbd_state = SDL_GetKeyboardState(NULL);

	
#if DEV == 1


	if(placement_mode) {
		state->scale = scale_placement;
		state->cam_x = cam_x_placement;
		state->cam_y = cam_y_placement;
		if(state->cam_y + 1/state->scale - 0.1 > 0.9) {
			state->cam_y = 0.9 - 1/state->scale + 0.1;
		}

		if(kbd_state[SDL_SCANCODE_LEFT]) {
			cam_x_placement-=0.1;
		} 
		if(kbd_state[SDL_SCANCODE_RIGHT]) {
			cam_x_placement+=0.1;
		} 
		if(kbd_state[SDL_SCANCODE_UP]) {
			cam_y_placement-=0.1;
		} 
		if(kbd_state[SDL_SCANCODE_DOWN]) {
			cam_y_placement+=0.1;
		} 

		mouse_flags = SDL_GetMouseState(&mouse_x, &mouse_y);
		int right_mouse_down = SDL_BUTTON_RMASK & mouse_flags;
		vec2 mouse_pos_world;
		mouse_pos_world.x = (mouse_x / state->width * 2 - 1) / ((float)state->height / state->width) / state->scale + state->cam_x; 
		mouse_pos_world.y = (mouse_y / state->height * 2 - 1) / state->scale + state->cam_y; 

		if(right_mouse_down) {
			if(has_selected_hold) {
				selected_hold->pos = mouse_pos_world;
				selected_hold->big = kbd_state[SDL_SCANCODE_LSHIFT];
			} else {
				int found_hold = 0;
				for(int i = 0; i < state->hold_count; ++i) {
					if(v2_magnitude(v2_sub(state->holds[i].pos, mouse_pos_world)) < state->holds[i].radius) {
						//state->holds[i].pos = mouse_pos_world;
						selected_hold = &state->holds[i];
						found_hold = 1;
						break;
					}
				}
				if(found_hold) {
					has_selected_hold = true;
				}
			}
		} else {
			has_selected_hold = false;
		}
	}

#endif
	if(state->cam_y + 1/state->scale - 0.1 > 0.9) {
		state->cam_y = 0.9 - 1/state->scale + 0.1;
	}



#if DEV == 1 
	if(!placement_mode) {
#endif
	state->robot.velocity.y += 0.05;
	state->arm_end.velocity.y += 0.05;
#if DEV == 1 
	}
#endif

	if(grabbed) {
		state->arm_lock_pos = state->arm_end.position;
		v2_fmult(state->arm_end.velocity, 0);
	}
#if DEV == 1 
	if(!placement_mode) {
#endif
		begin_ball_update_2d(&state->robot, 1./60);
	begin_ball_update_2d(&state->arm_end, 1./60);
#if DEV == 1 
	}
#endif



	SDL_SetRenderTarget(state->renderer, state->pixel_buffer);
	SDL_SetRenderDrawColor(state->renderer, 192, 192, 255, 255);
	SDL_RenderClear(state->renderer);
	SDL_SetRenderScale(state->renderer, (float)state->pixel_buffer->w /  state->width,  (float)state->pixel_buffer->h /  state->height);

	float aspect_ratio = (float)state->height / state->width;

	float screenspace_robot_center_x = TO_SCREENSPACE(state->robot.position.x, state->cam_x, state->width, aspect_ratio);
	float screenspace_robot_center_y = TO_SCREENSPACE(state->robot.position.y, state->cam_y, state->height, 1);

	float wished_arm_angle = atan2(mouse_y - screenspace_robot_center_y, mouse_x - screenspace_robot_center_x);
	float real_arm_angle = atan2(state->arm_end.position.y - state->robot.position.y, state->arm_end.position.x - state->robot.position.x);

	float arm_angle_diff = fabs(wished_arm_angle - real_arm_angle);
	//arm_angle_diff *= arm_angle_diff;
	arm_angle_diff = 1;

#if DEV == 1
	if(!placement_mode) {
#endif
	if(grabbed) {
		state->arm_end.mass = 100;
		state->arm_end.position = state->arm_lock_pos;
	} else {
		state->arm_end.position.x += cos(wished_arm_angle) * 0.1 * arm_angle_diff;
		state->arm_end.position.y += sin(wished_arm_angle) * 0.1 * arm_angle_diff;
		state->arm_end.mass = 0.00001;
	}
#if DEV == 1
	}
#endif

	//float arm_angle_diff = state->arm_angle - wished_arm_angle;
	//https://stackoverflow.com/questions/11498169/dealing-with-angle-wrap-in-c-code

	/*arm_angle_diff = fmod(arm_angle_diff + M_PI, 2*M_PI);
	if(arm_angle_diff < 0) {
		arm_angle_diff += 2*M_PI;
	}
	arm_angle_diff -= M_PI;

	if(arm_angle_diff < 0) {
		state->arm_angle_vel += 0.1 * fabs(arm_angle_diff);
	}
	if(arm_angle_diff > 0) {
		state->arm_angle_vel -= 0.1 * fabs(arm_angle_diff);
	}

	state->arm_angle_vel *= 0.75;


	state->arm_angle += state->arm_angle_vel;*/



	/*if(mouse_down) {
		state->robot_pos_x = -(cos(state->arm_angle) * 0.5) + state->arm_end_x;
		state->robot_pos_y = -(sin(state->arm_angle) * 0.5) + state->arm_end_y;
		
	} else {
		state->arm_end_x = cos(state->arm_angle) * 0.5 + state->robot_pos_x;
		state->arm_end_y = sin(state->arm_angle) * 0.5 + state->robot_pos_y;
	}*/


	//float screenspace_arm_end_pos_x = TO_SCREENSPACE(state->arm_end_x * aspect_ratio, state->cam_x, state->width);
	//float screenspace_arm_end_pos_y = TO_SCREENSPACE(state->arm_end_y, state->cam_y, state->height);

	float floor_y = TO_SCREENSPACE(0.9, state->cam_y, state->height, 1);

	//state->robot_velocity_y += 0.001;

	//state->cam_x = (state->cam_x + state->robot_pos_x) * 0.5;


	float robot_width = state->robot.radius/2;
	float robot_height = state->robot.radius/2;

	/*if(state->robot.position.y > 0.9 - robot_height) {
		state->robot.position.y = 0.9 - robot_height;
		float x_vel = state->robot_pos_x - state->robot_prev_x;
		state->robot_pos_x += x_vel * -0.1;
	}*/
	vec2 output_ptr[2];

	bool grounded = 0;

	vec2 curr_pos = state->robot.position;
	solve_constraint_2d(boundary_constraint_2d, (vec2*[]){&state->robot.position}, output_ptr, (float[]){1}, 1, &(boundary_args_2d){(vec2){0, 1}, (vec2){0, -1}, state->robot.radius}, 1/60., 0, INEQ_GREATER);
	grounded = curr_pos.x != state->robot.position.x || curr_pos.y != state->robot.position.y;

	solve_constraint_2d(boundary_constraint_2d, (vec2*[]){&state->arm_end.position}, output_ptr, (float[]){1}, 1, &(boundary_args_2d){(vec2){0, 1}, (vec2){0, -1}, state->arm_end.radius}, 1/60., 0, INEQ_GREATER);

	if(kbd_state[SDL_SCANCODE_SPACE]) {
		state->arm_len = state->arm_len * 0.6 + 0.3 * 0.4;
	} else {
		state->arm_len = state->arm_len * 0.8 + 0.5 * 0.2;
	}

	if(kbd_state[SDL_SCANCODE_A] && (grabbed || state->robot.velocity.x > -3)) {
		state->robot.position.x -= 0.001;
	}
	if(kbd_state[SDL_SCANCODE_D] && (grabbed || state->robot.velocity.x < 3)) {
		state->robot.position.x += 0.001;
	}


	solve_constraint_2d(distance_constraint_2d, (vec2*[]){&state->robot.position, &state->arm_end.position}, output_ptr, (float[]){1/state->robot.mass, 1/state->arm_end.mass}, 2, (float[]){state->arm_len}, 1/60., 0, EQUALITY);


	screenspace_robot_center_x = TO_SCREENSPACE(state->robot.position.x, state->cam_x, state->width, aspect_ratio);
	screenspace_robot_center_y = TO_SCREENSPACE(state->robot.position.y, state->cam_y, state->height, 1);

	float screenspace_arm_center_x = TO_SCREENSPACE(state->arm_end.position.x, state->cam_x, state->width, aspect_ratio);
	float screenspace_arm_center_y = TO_SCREENSPACE(state->arm_end.position.y, state->cam_y, state->height, 1);

	//float robot_width_scsp = TO_SCREENSPACE(robot_width * aspect_ratio, 0, state->width);
	//float robot_height_scsp = TO_SCREENSPACE(robot_height, 0, state->width);
	//float robot_width_scsp = robot_width * state->width * aspect_ratio;
	float robot_width_scsp = WIDTH_TO_SCREENSPACE(robot_width, state->width, aspect_ratio);
	
	float robot_height_scsp = WIDTH_TO_SCREENSPACE(robot_height, state->height, 1);

	SDL_SetRenderDrawColor(state->renderer, 255, 0, 0, 255);


	SDL_RenderTexture(state->renderer, state->tutorial_hop_text, NULL, &(SDL_FRect){TO_SCREENSPACE(-0.5, state->cam_x, state->width, aspect_ratio) - 128 * 1 * state->scale * aspect_ratio,TO_SCREENSPACE(0.3, state->cam_y, state->height, 1), 128 * 2 * state->scale * aspect_ratio, 32 * 2 * state->scale});
	SDL_RenderTexture(state->renderer, state->tutorial_swing_text, NULL, &(SDL_FRect){TO_SCREENSPACE(0.5, state->cam_x, state->width, aspect_ratio) - 256 * 1 * state->scale * aspect_ratio,TO_SCREENSPACE(0.3, state->cam_y, state->height, 1), 256 * 2 * state->scale * aspect_ratio, 32 * 2 * state->scale});
	SDL_RenderTexture(state->renderer, state->tutorial_grab_text, NULL, &(SDL_FRect){TO_SCREENSPACE(0.15, state->cam_x, state->width, aspect_ratio) - 256 * 1 * state->scale * aspect_ratio,TO_SCREENSPACE(-0.5, state->cam_y, state->height, 1), 256 * 2 * state->scale * aspect_ratio, 32 * 2 * state->scale});

	SDL_RenderTexture(state->renderer, state->tutorial_retract_text, NULL, &(SDL_FRect){TO_SCREENSPACE(2, state->cam_x, state->width, aspect_ratio) - 256 * 1.5 * state->scale * aspect_ratio,TO_SCREENSPACE(-3.5, state->cam_y, state->height, 1), 256 * 3 * state->scale * aspect_ratio, 32 * 3 * state->scale});

	SDL_RenderTexture(state->renderer, state->win_text, NULL, &(SDL_FRect){TO_SCREENSPACE(hold_data[hold_data_count-1].pos.x, state->cam_x, state->width, aspect_ratio) - 128 * 1.5 * state->scale * aspect_ratio,TO_SCREENSPACE(hold_data[hold_data_count-1].pos.y-1, state->cam_y, state->height, 1), 128 * 3 * state->scale * aspect_ratio, 64 * 3 * state->scale});


	for(int i = 0; i < state->hold_count; i++) {
		float width = WIDTH_TO_SCREENSPACE(state->holds[i].radius, state->width, aspect_ratio);
		float height = WIDTH_TO_SCREENSPACE(state->holds[i].radius, state->height, 1);

		float x = TO_SCREENSPACE(state->holds[i].pos.x, state->cam_x, state->width, aspect_ratio);
		float y = TO_SCREENSPACE(state->holds[i].pos.y, state->cam_y, state->height, 1);
		//SDL_RenderRect(state->renderer, &(SDL_FRect){x - width / 2, y - height / 2, width, height});
		SDL_FRect hold_rect = {x- width / 2, y - height / 2, width, height};
#if DEV == 1
		if(state->holds[i].big && placement_mode) {
			SDL_SetTextureColorMod(state->hold_sprite, 128, 255, 255);
		}
#endif
		SDL_RenderTextureRotated(state->renderer, state->hold_sprite, NULL, &hold_rect, hash(i) * 360, NULL, SDL_FLIP_NONE);
#if DEV == 1
		if(state->holds[i].big && placement_mode) {
			SDL_SetTextureColorMod(state->hold_sprite, 255, 255, 255);
		}
#endif
	}


	float t = -((state->arm_len - 0.6) / (0.8 - 0.6) + 0.5);
	float offset = state->scale * ( (96. / 180) * state->width * aspect_ratio / 2/3) * t;
	SDL_FRect arm_srcrect = {offset /2, 0, 196-offset, 32};
	SDL_FRect arm_rect = {screenspace_robot_center_x, screenspace_robot_center_y - state->scale * (36./180) * state->height / 4, state->scale * (96. / 180) * state->width * aspect_ratio / 2-offset, state->scale *(36. / 180) * state->height / 2};
	SDL_FPoint arm_center = {0, state->scale * (36. / 180) * state->height / 4};
	if(grabbed) {
		SDL_RenderTextureRotated(state->renderer, state->armclose_sprite, &arm_srcrect, &arm_rect, real_arm_angle / M_PI * 180, &arm_center, SDL_FLIP_NONE);
	} else {
		SDL_RenderTextureRotated(state->renderer, state->armopen_sprite, &arm_srcrect, &arm_rect, real_arm_angle / M_PI * 180, &arm_center, SDL_FLIP_NONE);
	}
	SDL_FRect robot_rect = {screenspace_robot_center_x - robot_width_scsp / 2, screenspace_robot_center_y - robot_height_scsp / 2, robot_width_scsp, robot_height_scsp};

	SDL_RenderTexture(state->renderer, state->robot_sprite, NULL, &robot_rect);
	vec2 closest_hold_relative = v2_sub(state->holds[closest_index].pos, state->robot.position);
	float closest_hold_angle = atan2(
				closest_hold_relative.x,
				closest_hold_relative.y
			);

	float closest_hold_angle2 = atan2(
				closest_hold_relative.y,
				closest_hold_relative.x
			);
	float dist_lengthen = fmax(v2_magnitude(closest_hold_relative), 1);
	//SDL_FRect arrow_dstrect = {screenspace_robot_center_x - 11, screenspace_robot_center_y - (11 * dist_lengthen), 11 * 2, (11 * dist_lengthen) * 2 + 50};
	SDL_FRect arrow_dstrect = {screenspace_robot_center_x - 11*state->scale + cos(closest_hold_angle2) * 75 * state->scale, screenspace_robot_center_y - (11 * dist_lengthen * state->scale) + sin(closest_hold_angle2) * 75 * state->scale, 11 * 2 * state->scale, (11 * dist_lengthen) * 2 * state->scale};
	//SDL_FRect arrow_srcrect = {0, 0, state->arrow_sprite->w, state->arrow_sprite->h + 50};
	SDL_RenderTextureRotated(state->renderer, state->arrow_sprite, NULL, &arrow_dstrect, -closest_hold_angle / M_PI * 180 + 180, &(SDL_FPoint){arrow_dstrect.w / 2, arrow_dstrect.h / 2}, SDL_FLIP_NONE);

	//SDL_RenderRect(state->renderer, &robot_rect);
	//SDL_BlitSurface(st->robot_sprite, , );

	//SDL_RenderLine(state->renderer, screenspace_robot_center_x, screenspace_robot_center_y, screenspace_arm_center_x, screenspace_arm_center_y);

	/*SDL_RenderLine(state->renderer, 0, floor_y + 0, state->width, floor_y + 0);
	SDL_RenderLine(state->renderer, 0, floor_y + 1, state->width, floor_y + 1);
	SDL_RenderLine(state->renderer, 0, floor_y + 2, state->width, floor_y + 2);*/
	
	//SDL_RenderTextureTiled(state->renderer, state->dirt_sprite, NULL, 2, &(SDL_FRect){TO_SCREENSPACE(-10, state->cam_x, state->width, aspect_ratio), floor_y, robot_width_scsp * 100, robot_height_scsp});
	SDL_RenderTextureTiled(state->renderer, state->dirt_sprite, NULL, 1.5 * state->scale, &(SDL_FRect){TO_SCREENSPACE(-10, state->cam_x, state->width, aspect_ratio), floor_y, robot_width_scsp * 100, robot_height_scsp});

	SDL_RenderPresent(state->renderer);

	SDL_SetRenderTarget(state->renderer, NULL);


	SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, 255);
	SDL_RenderClear(state->renderer);
	SDL_RenderTexture(state->renderer, state->pixel_buffer, NULL, NULL);


#if DEV == 1 
	if(placement_mode) {
		SDL_SetRenderDrawColor(state->renderer, 255, 255, 255, 255);
		SDL_SetRenderScale(state->renderer, 1, 2);
		SDL_RenderDebugText(state->renderer, 0, 0, "Click adds hold, right click moves holds");
		SDL_RenderDebugText(state->renderer, 0, 10, "Arrow keys to move view, scroll for camera zoom");
		SDL_RenderDebugText(state->renderer, 0, 20, "LShift during add or move makes hold zoom out when grabbed");
	}
#endif

	
	SDL_RenderPresent(state->renderer);

#if DEV == 1
	if(!placement_mode) {
#endif
		end_ball_update_2d(&state->robot, 1/60.);
	end_ball_update_2d(&state->arm_end, 1/60.);
#if DEV == 1 
	}
#endif



	if(grounded && kbd_state[SDL_SCANCODE_W]) {
		state->robot.velocity.y = -1.5;
	}

	if(grounded) {
		state->robot.velocity = v2_fmult(state->robot.velocity, 0.95);
	}

	return SDL_APP_CONTINUE;
}
