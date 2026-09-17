#include "controller/TraceController.hpp"

namespace systrace {

TraceController::TraceController(
    std::unique_ptr<ITracer> tracer,
    std::unique_ptr<Statistics> statistics,
    std::unique_ptr<IExporter> exporter
)
    : tracer_(std::move(tracer)),
      statistics_(std::move(statistics)),
      exporter_(std::move(exporter)) {

    tracer_->addObserver(
        statistics_.get()
    );
}

void TraceController::run() {

    statistics_->startTimer();

    tracer_->start();
}

void TraceController::stop() {

    if (stopped_) {
        return;
    }

    stopped_ = true;

    tracer_->stop();

    statistics_->stopTimer();
}

TraceSnapshot TraceController::snapshot() const {
    return statistics_->snapshot();
}

} // namespace systrace