#!/bin/bash
# FxWeb 部署脚本 - 拉取最新代码、构建镜像、重启容器
set -e

FXWEB_DIR="/home/fxapp/FxWeb"
BACKUP_TAG="backup_$(date +%Y%m%d%H%M%S)"

echo "===== FxWeb 部署开始: $(date) ====="

# 1. 检查目录
if [ ! -d "$FXWEB_DIR" ]; then
    echo "ERROR: FxWeb 目录不存在: $FXWEB_DIR"
    exit 1
fi

cd "$FXWEB_DIR"

# 2. 拉取最新代码
echo "[1/4] 拉取最新代码..."
git fetch origin
BEFORE=$(git rev-parse HEAD)
git pull origin main
AFTER=$(git rev-parse HEAD)

if [ "$BEFORE" = "$AFTER" ]; then
    echo "代码已是最新，无需更新"
    exit 0
fi

echo "代码已更新: $BEFORE -> $AFTER"
git log --oneline "$BEFORE..$AFTER"

# 3. 确保 .env 文件存在
if [ ! -f .env ]; then
    echo "WARNING: .env 文件不存在，创建默认配置..."
    # 生成随机强密钥与默认管理员口令，避免硬编码弱凭据
    GEN_JWT_SECRET=$(openssl rand -hex 32)
    GEN_ADMIN_PWD=$(openssl rand -base64 18 | tr -dc 'A-Za-z0-9' | head -c 16)
    cat > .env << ENVEOF
DB_HOST=127.0.0.1
DB_PORT=3306
DB_USER=root
DB_PASS=fxPbx_2019
DB_NAME=fx_dev_db
REDIS_HOST=127.0.0.1
REDIS_PORT=9900
REDIS_PASS=fxPbx_2019
RABBIT_MQ_HOST=127.0.0.1
RABBIT_MQ_PORT=5672
RABBIT_MQ_USER=test
RABBIT_MQ_PASS=jackFx_2019
JWT_SECRET_KEY=${GEN_JWT_SECRET}
FX_DEFAULT_ADMIN_PASSWORD=${GEN_ADMIN_PWD}
ENVEOF
    echo "----------------------------------------------------------------"
    echo "首次部署已生成随机凭据，请立即妥善保存（.env 中已写入）："
    echo "  超级管理员账号 : admin"
    echo "  超级管理员口令 : ${GEN_ADMIN_PWD}"
    echo "  后端 JWT 密钥   : ${GEN_JWT_SECRET}"
    echo "----------------------------------------------------------------"
fi

# 4. 构建镜像
echo "[2/4] 构建 Docker 镜像..."
docker compose build --no-cache 2>&1

if [ $? -ne 0 ]; then
    echo "ERROR: Docker 镜像构建失败！"
    echo "回滚代码..."
    git reset --hard "$BEFORE"
    exit 1
fi

# 5. 重启容器
echo "[3/4] 重启容器..."
docker compose up -d --force-recreate

# 6. 验证
echo "[4/4] 验证容器状态..."
sleep 5

echo ""
echo "--- 容器状态 ---"
docker compose ps

echo ""
echo "--- 后端健康检查 ---"
sleep 3
curl -s http://127.0.0.1:8000/api/health 2>/dev/null || echo "后端尚未就绪，请稍后检查"

echo ""
echo "--- 前端检查 ---"
curl -s -o /dev/null -w "HTTP %{http_code}" http://127.0.0.1:80 2>/dev/null || echo "前端尚未就绪"

echo ""
echo "===== 部署完成: $(date) ====="
echo "登录页面: http://$(hostname -I | awk '{print $1}')/login"
echo "默认账号: admin / 口令见 .env 中的 FX_DEFAULT_ADMIN_PASSWORD (超级管理员)"
