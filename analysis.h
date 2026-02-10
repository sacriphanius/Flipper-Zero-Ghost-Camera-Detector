#pragma once

#include "ir_worker.h"
#include "sobe_app_i.h"
#include <furi.h>

typedef struct {
  SobeApp *app;
  SobeWorker *worker;
  FuriThread *thread;
} SobeAnalysis;

SobeAnalysis *sobe_analysis_alloc(SobeApp *app, SobeWorker *worker);
void sobe_analysis_free(SobeAnalysis *analysis);
void sobe_analysis_start(SobeAnalysis *analysis);
void sobe_analysis_stop(SobeAnalysis *analysis);
