# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -O2
LDFLAGS = -lm

# Directory structure
SRC_DIR = src
INC_DIR = include
DEMO_DIR = demo
BUILD_DIR = build
TEST_DIR = tests
FRAME_DIR = $(TEST_DIR)/test_frames
DEMO_OUTPUT = $(DEMO_DIR)/output

# Library source files
LIB_SRCS = $(SRC_DIR)/canvas.c \
           $(SRC_DIR)/math3d.c \
           $(SRC_DIR)/renderer.c \
           $(SRC_DIR)/lighting.c \
           $(SRC_DIR)/animation.c \
           $(SRC_DIR)/objloader.c
LIB_OBJS = $(LIB_SRCS:.c=.o)
LIB_TARGET = $(BUILD_DIR)/libtiny3d.a

# Demo
DEMO_SRC = $(DEMO_DIR)/main.c
DEMO_EXE = $(BUILD_DIR)/demo
DEMO_FRAMES = $(DEMO_OUTPUT)/frames/frame_%.ppm
DEMO_GIF = $(DEMO_OUTPUT)/demo_rotation.gif

# Tests
TEST_MATH_SRC = $(TEST_DIR)/test_math.c
TEST_PIPELINE_SRC = $(TEST_DIR)/test_pipeline.c
TEST_LIGHTING_SRC = $(TEST_DIR)/test_lighting.c

TEST_MATH_EXE = $(BUILD_DIR)/test_math
TEST_PIPELINE_EXE = $(BUILD_DIR)/test_pipeline
TEST_LIGHTING_EXE = $(BUILD_DIR)/test_lighting

MATH_GIF = $(FRAME_DIR)/cube-rotation.gif
PIPELINE_GIF = $(FRAME_DIR)/soccerball-pipeline.gif
LIGHTING_GIF = $(FRAME_DIR)/soccerball-lighting.gif

# Targets
.PHONY: all clean demo-gif test-gifs

all: $(LIB_TARGET) demo-gif test-gifs

# Build library
$(LIB_TARGET): $(LIB_OBJS)
	@mkdir -p $(BUILD_DIR)
	ar rcs $@ $^

# Compile source files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Build and run demo
$(DEMO_EXE): $(DEMO_SRC) $(LIB_TARGET)
	@mkdir -p $(DEMO_OUTPUT)/frames
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

demo-gif: $(DEMO_EXE)
	@echo ""
	@echo "---------------------------------------"
	@echo "-----Generating demo GIF animation-----"	
	@echo "---------------------------------------"
	@./$(DEMO_EXE)
	@ffmpeg -y -framerate 30 -i $(DEMO_OUTPUT)/frames/frame_%03d.ppm -vf "scale=500:-1" $(DEMO_GIF)

# Test builds
$(TEST_MATH_EXE): $(TEST_MATH_SRC) $(LIB_TARGET)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(TEST_PIPELINE_EXE): $(TEST_PIPELINE_SRC) $(LIB_TARGET)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(TEST_LIGHTING_EXE): $(TEST_LIGHTING_SRC) $(LIB_TARGET)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test-gifs: $(TEST_MATH_EXE) $(TEST_PIPELINE_EXE) $(TEST_LIGHTING_EXE)
	@echo ""
	@echo "----------------------------------------"
	@echo "-----Generating test GIF animations-----"
	@echo "----------------------------------------"
	@mkdir -p $(FRAME_DIR)/test_math $(FRAME_DIR)/test_pipeline $(FRAME_DIR)/test_lighting
	@./$(TEST_MATH_EXE)
	@./$(TEST_PIPELINE_EXE)
	@./$(TEST_LIGHTING_EXE)
	@ffmpeg -y -framerate 30 -i $(FRAME_DIR)/test_math/frame_%03d.ppm -vf "scale=400:-1" $(MATH_GIF)
	@ffmpeg -y -framerate 30 -i $(FRAME_DIR)/test_pipeline/frame_%03d.ppm -vf "scale=400:-1" $(PIPELINE_GIF)
	@ffmpeg -y -framerate 30 -i $(FRAME_DIR)/test_lighting/frame_%03d.ppm -vf "scale=400:-1" $(LIGHTING_GIF)
	@echo ""
	@echo "--------------------------------------"
	@echo "-----GIFs generated successfully!-----"
	@echo "--------------------------------------"


# Clean build artifacts, preserve .obj
clean:
	@echo "Cleaning up..."
	rm -f $(SRC_DIR)/*.o $(DEMO_DIR)/*.o
	rm -f $(BUILD_DIR)/libtiny3d.a $(BUILD_DIR)/demo
	rm -f $(BUILD_DIR)/test_math $(BUILD_DIR)/test_pipeline $(BUILD_DIR)/test_lighting
	find $(BUILD_DIR) -type f ! -name 'soccerball.obj' -delete
	rm -f $(FRAME_DIR)/test_math/*.ppm $(FRAME_DIR)/test_pipeline/*.ppm $(FRAME_DIR)/test_lighting/*.ppm
	rm -f $(MATH_GIF) $(PIPELINE_GIF) $(LIGHTING_GIF)
	rm -f $(DEMO_OUTPUT)/frames/*.ppm $(DEMO_OUTPUT)/*.gif $(DEMO_OUTPUT)/*.ppm
