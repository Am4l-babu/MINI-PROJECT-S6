"""
Data Migration Utility
Migrate data between databases or export/import historical sensor data
"""

import argparse
import json
import csv
from datetime import datetime
from influxdb_client import InfluxDBClient
import yaml
from loguru import logger

class DataMigration:
    def __init__(self, config_path='../config/db_config.yaml'):
        # Load configuration
        with open(config_path, 'r') as f:
            config = yaml.safe_load(f)

        influx_config = config.get('influxdb', {})

        self.client = InfluxDBClient(
            url=influx_config['url'],
            token=influx_config['token'],
            org=influx_config['org']
        )
        self.bucket = influx_config['bucket']
        self.org = influx_config['org']

        logger.info("Data migration utility initialized")

    def export_to_csv(self, output_file, hours=24, measurement='environment'):
        """Export sensor data to CSV file"""
        try:
            query_api = self.client.query_api()

            query = f'''
                from(bucket: "{self.bucket}")
                |> range(start: -{hours}h)
                |> filter(fn: (r) => r["_measurement"] == "{measurement}")
            '''

            result = query_api.query(query)

            # Open CSV file
            with open(output_file, 'w', newline='') as csvfile:
                fieldnames = ['timestamp', 'device_id', 'field', 'value']
                writer = csv.DictWriter(csvfile, fieldnames=fieldnames)
                writer.writeheader()

                count = 0
                for table in result:
                    for record in table.records:
                        writer.writerow({
                            'timestamp': record.get_time().isoformat(),
                            'device_id': record.values.get('device_id', 'unknown'),
                            'field': record.get_field(),
                            'value': record.get_value()
                        })
                        count += 1

            logger.info(f"Exported {count} records to {output_file}")
            return True

        except Exception as e:
            logger.error(f"Error exporting to CSV: {e}")
            return False

    def import_from_csv(self, input_file, measurement='environment'):
        """Import sensor data from CSV file"""
        try:
            write_api = self.client.write_api()

            with open(input_file, 'r') as csvfile:
                reader = csv.DictReader(csvfile)

                count = 0
                for row in reader:
                    # Create point
                    from influxdb_client import Point, WritePrecision

                    point = Point(measurement) \
                        .tag("device_id", row['device_id']) \
                        .field(row['field'], float(row['value'])) \
                        .time(row['timestamp'], WritePrecision.NS)

                    write_api.write(bucket=self.bucket, record=point)
                    count += 1

            logger.info(f"Imported {count} records from {input_file}")
            return True

        except Exception as e:
            logger.error(f"Error importing from CSV: {e}")
            return False

    def export_to_json(self, output_file, hours=24, measurement='environment'):
        """Export sensor data to JSON file"""
        try:
            query_api = self.client.query_api()

            query = f'''
                from(bucket: "{self.bucket}")
                |> range(start: -{hours}h)
                |> filter(fn: (r) => r["_measurement"] == "{measurement}")
            '''

            result = query_api.query(query)

            data = []
            for table in result:
                for record in table.records:
                    data.append({
                        'timestamp': record.get_time().isoformat(),
                        'device_id': record.values.get('device_id', 'unknown'),
                        'field': record.get_field(),
                        'value': record.get_value()
                    })

            with open(output_file, 'w') as jsonfile:
                json.dump(data, jsonfile, indent=2)

            logger.info(f"Exported {len(data)} records to {output_file}")
            return True

        except Exception as e:
            logger.error(f"Error exporting to JSON: {e}")
            return False

    def backup_database(self, output_path):
        """Create backup of entire database"""
        logger.info("Creating database backup...")
        # Implementation depends on InfluxDB version and setup
        # For InfluxDB 2.x, use CLI: influx backup /path/to/backup
        logger.warning("Use influx CLI for full database backups: influx backup /path/to/backup")

    def close(self):
        """Close database connection"""
        self.client.close()


def main():
    parser = argparse.ArgumentParser(description='Data Migration Utility for Micro-Farming System')
    parser.add_argument('action', choices=['export-csv', 'import-csv', 'export-json', 'backup'],
                        help='Migration action to perform')
    parser.add_argument('--file', required=True, help='Input/output file path')
    parser.add_argument('--hours', type=int, default=24, help='Hours of data to export')
    parser.add_argument('--measurement', default='environment', help='InfluxDB measurement name')

    args = parser.parse_args()

    migrator = DataMigration()

    try:
        if args.action == 'export-csv':
            migrator.export_to_csv(args.file, args.hours, args.measurement)
        elif args.action == 'import-csv':
            migrator.import_from_csv(args.file, args.measurement)
        elif args.action == 'export-json':
            migrator.export_to_json(args.file, args.hours, args.measurement)
        elif args.action == 'backup':
            migrator.backup_database(args.file)
    finally:
        migrator.close()


if __name__ == "__main__":
    main()
