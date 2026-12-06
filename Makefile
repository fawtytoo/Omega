################################################################################

TARGET = omega

CC = gcc

CFLAGS = -g -MMD -DNORMALUNIX -DLINUX
CFLAGS += -Wno-implicit-int -Wno-implicit-function-declaration
LDFLAGS = -lm -lSDL2

O = build

OBJS = $(O)/am_map.o $(O)/d_main.o $(O)/d_net.o $(O)/dutils.o $(O)/f_finale.o $(O)/g_game.o $(O)/hu_lib.o $(O)/hu_stuff.o $(O)/info.o $(O)/m_menu.o $(O)/m_misc.o $(O)/p_ceilng.o $(O)/p_doors.o $(O)/p_enemy.o $(O)/p_floor.o $(O)/p_inter.o $(O)/p_lights.o $(O)/p_map.o $(O)/p_maputl.o $(O)/p_mobj.o $(O)/p_plats.o $(O)/p_pspr.o $(O)/p_setup.o $(O)/p_sight.o $(O)/p_spec.o $(O)/p_switch.o $(O)/p_telept.o $(O)/p_tick.o $(O)/p_user.o $(O)/r_bsp.o $(O)/r_data.o $(O)/r_draw.o $(O)/r_main.o $(O)/r_plane.o $(O)/r_segs.o $(O)/r_things.o $(O)/sounds.o $(O)/s_sound.o $(O)/st_lib.o $(O)/st_stuff.o $(O)/tables.o $(O)/v_video.o $(O)/wi_stuff.o $(O)/w_wad.o $(O)/z_zone.o
OBJS += $(O)/i_main.o $(O)/i_sound.o $(O)/i_unix.o $(O)/i_sdl.o
OBJS += $(O)/dmx.o

all:	dir $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(O)/%.o:	src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET)
	rm -rf $(O)

dir:
	@mkdir -p $(O)

-include $(O)/*.d

################################################################################
