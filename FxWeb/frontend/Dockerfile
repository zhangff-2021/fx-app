FROM node:20-alpine AS build

# FX-fix: pin JsSIP version via build-arg so a missing npm version fails loudly
# instead of silently locking us to a broken JsSIP build.
ARG JSSIP_VERSION=3.13.8

WORKDIR /app

COPY package*.json ./
# FX-fix: rewrite the jssip dependency to the pinned version before install
# avoids the need to keep package.json in sync with each JsSIP upgrade
RUN npm config set registry https://registry.npmmirror.com && \
    sed -i "s|\"jssip\": *\"3.13.8\"|\"jssip\": \"${JSSIP_VERSION}\"|" package.json && \
    cat package.json | grep jssip && \
    npm install

COPY . .
RUN npm run build

FROM nginx:alpine

# Generate self-signed SSL certificate inside the container
RUN apk add --no-cache openssl && \
    mkdir -p /etc/nginx/ssl && \
    openssl req -x509 -nodes -days 365 -newkey rsa:2048 \
        -keyout /etc/nginx/ssl/server.key \
        -out /etc/nginx/ssl/server.crt \
        -subj "/C=CN/ST=BJ/L=BJ/O=FXAPP/CN=172.16.190.133"

COPY --from=build /app/dist /usr/share/nginx/html
COPY nginx.conf /etc/nginx/conf.d/default.conf

EXPOSE 80 443

CMD ["nginx", "-g", "daemon off;"]
