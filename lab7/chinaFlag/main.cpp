#include "ChinaFlagApp.h"

int main()
{
    try
    {
        FlagApp app(900, 600, "China Flag");
        app.Run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }
    return 0;
}