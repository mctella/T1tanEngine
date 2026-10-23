#include "InitError.h"

#include <exception>

InitError::InitError() :
    std::exception(),
    msg( SDL_GetError() )
{
}

InitError::InitError( const std::string & m ) :
    std::exception(),
    msg( m )
{
}

InitError::~InitError() throw()
{
}

const char * InitError::what() const throw()
{
    return msg.c_str();
}
