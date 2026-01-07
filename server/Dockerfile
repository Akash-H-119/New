# Stage 1: build (if you have any compile step) — optional for plain Express
FROM node:20-alpine AS deps
WORKDIR /usr/src/app
COPY package*.json ./
# install prod deps only if you prefer, or full install
RUN npm ci --only=production

# Stage 2: final image
FROM node:20-alpine
WORKDIR /usr/index

# copy installed deps from previous stage
COPY --from=deps /usr/src/app/node_modules ./node_modules

# copy app sources
COPY . .

# expose port (Heroku will override using PORT env)
ENV NODE_ENV=production
EXPOSE 4000

# start (make sure your app listens on process.env.PORT)
CMD ["node", "index.js"]


