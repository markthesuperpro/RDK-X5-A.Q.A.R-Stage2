URL="https://archive.d-robotics.cc/downloads/rdk_model_zoo/rdk_x5/ultralytics_YOLO/yolov8m_pose_bayese_640x640_nv12.bin"

CACHE="${XDG_CACHE_HOME:-$HOME/.cache}/rdk-models"
NAME="yolov8m_pose_bayese_640x640_nv12.bin"

mkdir -p "$CACHE"

FILE="$CACHE/$NAME"
PART="$FILE.part"

if [ -s "$FILE" ]; then
    echo "Already cached: $FILE"
else
    touch "$PART"

    curl \
        --fail \
        --location \
        --show-error \
        --retry 5 \
        --retry-all-errors \
        --retry-delay 2 \
        --connect-timeout 20 \
        --continue-at - \
        --output "$PART" \
        "$URL" &&
    mv "$PART" "$FILE"
fi

echo "Model cache:"
ls -lh "$FILE"
sha256sum "$FILE"