CC       = gcc
CFLAGS   = -Wall -Wextra -pedantic 
INCLUDES = -Iinclude -Iinclude/epidemic_sim -Iinclude/citizen_manager -Iinclude/press_agency 
LDFLAGS  = -lrt -pthread
DOC = doxygen


# -----------------------------------------------------------------------------
#                                   DIR 
# -----------------------------------------------------------------------------
BIN_DIR   = bin
BUILD_DIR = build
DOC_DIR = doc
DOXYGEN_CFG = $(DOC_DIR)/Doxyfile

# -----------------------------------------------------------------------------
#                                COMMON SOURCES 
# -----------------------------------------------------------------------------
COMMON_SRCS = src/city.c src/citizen.c src/square.c

COMMON_OBJS = $(COMMON_SRCS:src/%.c=$(BUILD_DIR)/%.o)

# -----------------------------------------------------------------------------
#                                 SOURCE FILES 
# -----------------------------------------------------------------------------

# epidemic_sim
EPIDEMIC_SIM_SRCS = src/epidemic_sim/main.c src/epidemic_sim/epidemic_sim.c
EPIDEMIC_SIM_OBJS = $(EPIDEMIC_SIM_SRCS:src/%.c=$(BUILD_DIR)/%.o)

# citizen_manager
CITIZEN_MANAGER_SRCS = src/citizen_manager/main.c src/citizen_manager/citizen_manager.c
CITIZEN_MANAGER_OBJS = $(CITIZEN_MANAGER_SRCS:src/%.c=$(BUILD_DIR)/%.o)

# press_agency
PRESS_AGENCY_SRCS = src/press_agency/main.c src/press_agency/press_agency.c
PRESS_AGENCY_OBJS = $(PRESS_AGENCY_SRCS:src/%.c=$(BUILD_DIR)/%.o)

# timer
TIMER_SRCS = src/timer/main.c 
TIMER_OBJS = $(TIMER_SRCS:src/%.c=$(BUILD_DIR)/%.o)

# manager
MANAGER_SRCS = src/manager.c
MANAGER_OBJS = $(MANAGER_SRCS:src/%.c=$(BUILD_DIR)/%.o)

# tests
TEST_SRCS = tests/test_citizen.c \
            tests/test_square.c \
            tests/main.c \
            tests/test_city.c
TEST_OBJS = $(TEST_SRCS:tests/%.c=$(BUILD_DIR)/tests/%.o)

# -----------------------------------------------------------------------------
#                                COMMON INCLUDE 
# -----------------------------------------------------------------------------
COMMON_INCLUDE = include/city.h include/citizen.h include/square.h

# -----------------------------------------------------------------------------
#                                 INCLUDE FILES 
# -----------------------------------------------------------------------------

# epidemic_sim
EPIDEMIC_SIM_INCLUDE = include/epidemic_sim/epidemic_sim.h

# citizen_manager
CITIZEN_MANAGER_INCLUDE = include/citizen_manager/citizen_manager.h include/epidemic_sim/epidemic_sim.h

# press_agency
PRESS_AGENCY_INCLUDE = include/press_agency/press_agency.h include/epidemic_sim/epidemic_sim.h

# timer
TIMER_INCLUDE = include/epidemic_sim/epidemic_sim.h

# manager
MANAGER_INCLUDE = include/epidemic_sim/epidemic_sim.h

# -----------------------------------------------------------------------------
#                                 TARGET 
# -----------------------------------------------------------------------------

.PHONY: all clean epidemic_sim citizen_manager timer press_agency test manager docs clean_docs

all: manager 

manager: epidemic_sim citizen_manager timer press_agency
manager: $(BIN_DIR)/manager

epidemic_sim: $(BIN_DIR)/epidemic_sim

citizen_manager: $(BIN_DIR)/citizen_manager

press_agency: $(BIN_DIR)/press_agency

timer: $(BIN_DIR)/timer

test: $(BIN_DIR)/test

# -----------------------------------------------------------------------------
#                                 LINK 
# -----------------------------------------------------------------------------

$(BIN_DIR)/epidemic_sim: $(COMMON_OBJS) $(EPIDEMIC_SIM_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(BIN_DIR)/citizen_manager: $(COMMON_OBJS) $(CITIZEN_MANAGER_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(BIN_DIR)/press_agency: $(COMMON_OBJS) $(PRESS_AGENCY_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(BIN_DIR)/timer: $(COMMON_OBJS) $(TIMER_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)


$(BIN_DIR)/manager: $(MANAGER_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(BIN_DIR)/test: $(COMMON_OBJS) $(TEST_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $^ -o $@ $(LDFLAGS)

# -----------------------------------------------------------------------------
#                                 .o Generation 
# -----------------------------------------------------------------------------

$(COMMON_OBJS):          $(COMMON_INCLUDE)

$(EPIDEMIC_SIM_OBJS):    $(COMMON_INCLUDE) $(EPIDEMIC_SIM_INCLUDE)
$(CITIZEN_MANAGER_OBJS): $(COMMON_INCLUDE) $(CITIZEN_MANAGER_INCLUDE)
$(PRESS_AGENCY_OBJS):    $(COMMON_INCLUDE) $(PRESS_AGENCY_INCLUDE)
$(TIMER_OBJS):           $(COMMON_INCLUDE) $(TIMER_INCLUDE)
$(MANAGER_OBJS):         $(COMMON_INCLUDE) $(MANAGER_INCLUDE)
$(TEST_OBJS):            $(COMMON_INCLUDE)



$(BUILD_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/tests/%.o: tests/%.c
	@mkdir -p $(dir $@)
	$(CC) $(INCLUDES) -c $< -o $@

# -----------------------------------------------------------------------------
#                                 DOC 
# -----------------------------------------------------------------------------

docs : 
	$(DOC) $(DOXYGEN_CFG)

clean_docs :
	@rm -rf $(DOC_DIR)/html

# -----------------------------------------------------------------------------
#                                 CLEAN 
# -----------------------------------------------------------------------------
clean:
	@rm -rf $(BUILD_DIR) $(BIN_DIR) evolution.json
