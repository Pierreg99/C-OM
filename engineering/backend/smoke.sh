#!/usr/bin/env bash
set -euo pipefail
dotnet build engineering/backend/Backend.csproj
dotnet engineering/backend/bin/Debug/net8.0/Backend.dll --urls http://127.0.0.1:5187 > backend.log 2>&1 &
pid=$!
trap 'kill "$pid" 2>/dev/null || true' EXIT
for i in {1..30}; do
  if curl -fsS http://127.0.0.1:5187/health >/dev/null; then break; fi
  sleep 1
done
curl -fsS http://127.0.0.1:5187/health | python3 -c 'import json,sys; assert json.load(sys.stdin)["status"]=="ok"'
curl -fsS 'http://127.0.0.1:5187/add?a=20&b=22' | python3 -c 'import json,sys; assert json.load(sys.stdin)["value"]==42'
test "$(curl -s -o /dev/null -w '%{http_code}' 'http://127.0.0.1:5187/add?a=2147483647&b=1')" = 400
