$Script:TargetEnvironment='native-dev'

# initialize submodules in ./lib folder
git submodule init && git submodule update
# initialize submodules libraries in ./lib
git submodule foreach 'git submodule init && git submodule update'

./invoke-pio.ps1 run --environment $TargetEnvironment
& "./.pio/build/$TargetEnvironment/program"
