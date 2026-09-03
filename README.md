# OGLTE
Low level, OpenGL template/engine based on Unityvgame development flow.
Currently developped under debian 9

Dependenccies
freeglut3-dev libpng g++ libfreetype6 libfreetype6-dev

Configuration
Remote profiling is opt-in. Export OGLE_PROFILING_HOST (and optionally
OGLE_PROFILING_PORT, default 9000) to stream profile data to a listener; with
the host unset the engine compiles profile data locally only. See .env.example
