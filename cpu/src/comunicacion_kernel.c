#if 0
void ciclo_instruccion(t_socket socket_kernel, t_socket socket_memoria) {
    while (true) {
        PCB* pcb = recibir_pcb(socket_kernel);
        if (pcb == NULL) {
            log_error(logger, "Error al recibir PCB.");
            break;
        }

        log_info(logger, "Recibido PCB del proceso %d con PC=%d", pcb->pid, pcb->program_counter);

        //Simulación de ejecución
        sleep(1);

        //Simulamos que terminó el proceso
        respuesta_cpu* respuesta = malloc(sizeof(respuesta_cpu));
        respuesta->pid = pcb->pid;
        respuesta->motivo = MOTIVO_FIN;

        manejar_devolucion_proceso(respuesta, pcb);

        destruir_pcb(pcb);
        free(respuesta);
    }
}

#endif
