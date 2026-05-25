#include "CannabolaApp.h"

int main()
{
    try 
    {
        CannabolaApp app(800, 800, "Cannabola");
        app.Run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Fatal Error: " << e.what() << std::endl;
        return -1;
    }

    return 0;
}