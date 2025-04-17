#include <utils/hello.h>

int main(int argc, char* argv[]) {
    saludar("memoria");

    t_log *logger = iniciar_logger("memoria.log","CPU");
    t_config *config = iniciar_config("memoria.cfg", logger);
    
    log_destroy(logger);
    config_destroy(config);
    return 0;
}
