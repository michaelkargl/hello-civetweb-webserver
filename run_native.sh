_target_environment='native-dev'

if ./build_env.sh --environment "$_target_environment"
then
    # run
    ./.pio/build/$_target_environment/program
fi
