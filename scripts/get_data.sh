#!/bin/bash

set -e

SCRIPT_DIR=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" &> /dev/null && pwd)

pushd "$SCRIPT_DIR" > /dev/null

pushd .. > /dev/null

mkdir -p MNIST_DATA

pushd MNIST_DATA

echo "Downloading files to: $(pwd)"

curl -O https://ossci-datasets.s3.amazonaws.com/mnist/train-images-idx3-ubyte.gz
curl -O https://ossci-datasets.s3.amazonaws.com/mnist/train-labels-idx1-ubyte.gz
curl -O https://ossci-datasets.s3.amazonaws.com/mnist/t10k-images-idx3-ubyte.gz
curl -O https://ossci-datasets.s3.amazonaws.com/mnist/t10k-labels-idx1-ubyte.gz

mkdir -p train
mkdir -p test

mv train-images-idx3-ubyte.gz ./train
mv train-labels-idx1-ubyte.gz ./train
mv t10k-images-idx3-ubyte.gz ./test
mv t10k-labels-idx1-ubyte.gz ./test

gunzip -f ./train/*.gz
gunzip -f ./test/*.gz

rm ./train/*.gz
rm ./test/*.gz

popd > /dev/null
popd > /dev/null