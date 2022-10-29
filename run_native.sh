_target_environment='native-dev'

if ./build_env.sh --environment "$_target_environment"
then
    ./.pio/build/$_target_environment/program
fi
