---
title: Pistachio
date: 08-17-2025
summary: Lightweight Raspberry Pi setup for RSS/DNS service.
draft: true
tags: post,raspberry-pi
---

## Pre Outline

* Past setup
    * FreshRSS - too heavy for me
    * Pihole – great, talk about why
    * Docker with portainer
    * Last homelab setup was an old Xeon my dad gave me, idled at 45W, very loud

**Goals:** Reduce load on server and noise

* DietPi
    * My setup process
* Pihole
    * Dietpi install
* Miniflux
    * Postgres DietPi
    * Postgres config
    * Not using TCP/IP and using socket instead
* Reverse proxy
    * Nginx dietpi
    * nginx config
* Tailscale
    * Serve
    * Trusting certs (tailscale cert)
    
## DietPi

[This is malfo]rmed](https://sakldjflsadjflkj%

Simple, fast, and efficient. Boom boom boom. Opted for dropbear as the ssh client because it's lightweight.

Installed through dietpi-software:

* **Pi-hole** – 
* **Tailscale** – The Wireguard mesh VPN
* **Nginx** – We'll need the reverse proxy to access multiple services from the one endpoint.
* **PostgreSQL** – Theres some unique things about the DietPi Postgres install as we'll see later.

## Pihole Configuration


    
## Miniflux Install

I needed a replacement for FreshRSS. After some research, I started looking into [Miniflux](https://miniflux.app). INSERT POINTS HERE FROM WEBSITE

Miniflux offers paid hosting for $15/year ($1.25/month) at the time of writing, which is very competitive compared to other paid offerings like [Feedbin](https://feedbin.com) at $5/month. However, because it's open source, I'm just going to stick with self-hosting.

The [documentation](https://miniflux.app/docs/index.html) is very good, I will definitely refer back if I ever publicly release any software–[the 1000th static site generator anyone?](https://samburkhard.com/static-site-gen)

## Nginx Setup

I used old tried and true Nginx for this.

## Serving with Tailscale

I love Tailscale. A previous coworker once gave me a Tailscale sticker because I wouldn't stop talking about it. 
