-- FXCall Web Application Database Schema

CREATE DATABASE IF NOT EXISTS fx_dev_db CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE fx_dev_db;

-- CDR (Call Detail Records) table
CREATE TABLE IF NOT EXISTS cdr_records (
    id INT AUTO_INCREMENT PRIMARY KEY,
    call_id VARCHAR(128) NOT NULL,
    caller VARCHAR(64) NOT NULL,
    callee VARCHAR(64) NOT NULL,
    start_time DATETIME NOT NULL,
    end_time DATETIME DEFAULT NULL,
    duration INT DEFAULT 0,
    status VARCHAR(32) DEFAULT 'ringing',
    direction VARCHAR(16) DEFAULT 'inbound',
    channel_name VARCHAR(256) DEFAULT '',
    channel_uuid VARCHAR(128) DEFAULT '',
    hangup_cause VARCHAR(64) DEFAULT '',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    INDEX idx_caller (caller),
    INDEX idx_callee (callee),
    INDEX idx_start_time (start_time),
    INDEX idx_call_id (call_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- Gateways table
CREATE TABLE IF NOT EXISTS gateways (
    id INT AUTO_INCREMENT PRIMARY KEY,
    gateway_name VARCHAR(128) NOT NULL UNIQUE,
    gateway_ip VARCHAR(64) NOT NULL,
    gateway_port INT DEFAULT 9080,
    transport VARCHAR(16) DEFAULT 'udp',
    register_flag TINYINT(1) DEFAULT 1,
    status VARCHAR(32) DEFAULT 'inactive',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- Extensions table
CREATE TABLE IF NOT EXISTS extensions (
    id INT AUTO_INCREMENT PRIMARY KEY,
    ext_number VARCHAR(32) NOT NULL UNIQUE,
    ext_name VARCHAR(128) DEFAULT '',
    ext_type VARCHAR(32) DEFAULT 'user',
    group_id INT DEFAULT 0,
    status VARCHAR(32) DEFAULT 'available',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- IVR configurations table
CREATE TABLE IF NOT EXISTS ivr_configs (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(128) NOT NULL,
    filename VARCHAR(256) NOT NULL,
    content JSON,
    is_active TINYINT(1) DEFAULT 1,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- Insert sample data
INSERT INTO cdr_records (call_id, caller, callee, start_time, end_time, duration, status, direction)
VALUES
    ('call_001', '13800138000', '1001', '2026-06-11 10:00:00', '2026-06-11 10:05:30', 330, 'completed', 'inbound'),
    ('call_002', '1001', '13900139000', '2026-06-11 10:10:00', '2026-06-11 10:12:45', 165, 'completed', 'outbound'),
    ('call_003', '13700137000', '1002', '2026-06-11 10:15:00', NULL, 0, 'ringing', 'inbound'),
    ('call_004', '13600136000', '1001', '2026-06-11 09:30:00', '2026-06-11 09:30:15', 15, 'missed', 'inbound');

INSERT INTO gateways (gateway_name, gateway_ip, gateway_port, transport, register_flag, status)
VALUES
    ('trunk_china_telecom', '58.240.254.106', 9080, 'udp', 1, 'active'),
    ('trunk_china_unicom', '39.105.106.62', 9003, 'udp', 1, 'active'),
    ('test_gateway', '192.168.1.100', 5060, 'tcp', 0, 'inactive');

INSERT INTO extensions (ext_number, ext_name, ext_type, group_id, status)
VALUES
    ('1001', '客服坐席1', 'user', 1, 'available'),
    ('1002', '客服坐席2', 'user', 1, 'busy'),
    ('1003', '客服坐席3', 'user', 1, 'available'),
    ('2001', '技术支持1', 'user', 2, 'available');
