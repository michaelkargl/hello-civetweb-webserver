_target_environment='native-dev'

if ./build_env.sh --environment "$_target_environment"
then
    # run
    if docker compose version; then
      docker compose up
    else
      ./.pio/build/$_target_environment/program
    fi
fi
