# **************************************************************************** #
#                                    PROGRAM                                   #
# **************************************************************************** #

.DEFAULT_GOAL := all
NAME          := ircserv

# **************************************************************************** #
#                                     TOOLS                                    #
# **************************************************************************** #

CXX       := c++
CXXFLAGS  := -Wall -Wextra -Werror -std=c++98
DEP_FLAGS := -MMD -MP
RM        := rm -rf

# **************************************************************************** #
#                                  DIRECTORIES                                 #
# **************************************************************************** #

SRCS_DIR  := src
INCLD_DIR := include
OBJS_DIR  := objs

INCLD_FLAG := -I$(INCLD_DIR)

# **************************************************************************** #
#                                    SOURCES                                   #
# **************************************************************************** #
# Chemins relatifs à $(SRCS_DIR)

SRCS= commands/cap.cpp commands/invite.cpp commands/join.cpp commands/kick.cpp commands/mode.cpp commands/nick.cpp commands/part.cpp commands/pass.cpp commands/ping.cpp commands/privmsg.cpp commands/quit.cpp commands/topic.cpp commands/user.cpp core/Channel.cpp core/Server/ServerUtils.cpp core/Server/Server.cpp core/dispatcher.cpp core/Client.cpp core/clientIO.cpp main.cpp net/ServerAccept.cpp net/ServerInit.cpp net/ServRecv.cpp net/ServerSelect.cpp net/ServerSend.cpp protocol/ServerBroadcast.cpp protocol/ircBuild.cpp protocol/ircParse.cpp protocol/ircReplies.cpp protocol/ircValidation.cpp protocol/parseInt.cpp tools/Bot.cpp tools/log_style.cpp tools/log_format.cpp tools/log_events.cpp tools/log_status.cpp utils/checkArgs.cpp utils/signal.cpp 

# **************************************************************************** #
#                                    OBJECTS                                   #
# **************************************************************************** #

OBJS := $(patsubst %.cpp,$(OBJS_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

# **************************************************************************** #
#                                     RULES                                    #
# **************************************************************************** #

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

-include $(DEPS)

$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(DEP_FLAGS) $(CXXFLAGS) $(INCLD_FLAG) -c $< -o $@

clean:
	$(RM) $(OBJS_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
