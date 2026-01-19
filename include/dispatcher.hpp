

#ifndef DISPATCHER_HPP
# define DISPATCHER_HPP

# include <string>
# include <vector>

class Client;
class Channel;

/*
** Command execution status returned by handlers.
** Keep it small and explicit.
*/
enum e_cmd_status
{
	CMD_OK,
	CMD_DROP_CLIENT
};

/*
** Command table entry
** - name            : canonical command name (UPPERCASE)
** - handler         : function implementing the command
** - preAuthAllowed  : true if command can be used before registration
*/


#endif
