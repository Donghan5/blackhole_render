NAME	= blackhole

CC		= gcc
CFLAGS	= -Wall -Wextra -Werror -O2 -flto -std=c99
SDL_CFLAGS	= $(shell sdl2-config --cflags)
LDLIBS	= $(shell sdl2-config --libs) -lavif -lm

MODULES	= src/math/vec3.c \
		  src/rk4/rk4.c \
		  src/geodesic/geodesic.c \
		  src/accretion/accretion.c
SRCS	= src/main.c \
		  src/camera/camera.c \
		  src/background/background.c \
		  src/render/render.c \
		  $(MODULES)
TESTS	= test_rk4 test_geodesic test_accretion

OBJDIR	= obj
OBJS	= $(SRCS:src/%.c=$(OBJDIR)/%.o)
MODULE_OBJS	= $(MODULES:src/%.c=$(OBJDIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@ $(LDLIBS)

$(OBJDIR)/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(SDL_CFLAGS) -MMD -c $< -o $@

# The tests need neither SDL2 nor libavif.
test_%: $(OBJDIR)/%/test.o $(MODULE_OBJS)
	$(CC) $(CFLAGS) $^ -o $@ -lm

test: SDL_CFLAGS =
test: $(TESTS)
	@for test in $(TESTS); do ./$$test || exit 1; done

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME) $(TESTS)

re: fclean
	$(MAKE) all

-include $(OBJS:.o=.d)

.PRECIOUS: $(OBJDIR)/%.o
.PHONY: all test clean fclean re
