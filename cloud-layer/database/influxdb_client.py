"""
InfluxDB Client for Time-Series Data Storage
"""

from influxdb_client import InfluxDBClient as InfluxClient, Point, WritePrecision
from influxdb_client.client.write_api import SYNCHRONOUS
from loguru import logger
from datetime import datetime, timedelta
import yaml
import os

class InfluxDBClient:
    def __init__(self):
        # Load configuration
        config_path = os.path.join('..', 'config', 'db_config.yaml')

        if os.path.exists(config_path):
            with open(config_path, 'r') as f:
                config = yaml.safe_load(f)
            db_config = config.get('influxdb', {})
        else:
            # Default configuration
            db_config = {
                'url': 'http://localhost:8086',
                'token': 'your-token',
                'org': 'farming',
                'bucket': 'sensor_data'
            }

        self.url = db_config['url']
        self.token = db_config['token']
        self.org = db_config['org']
        self.bucket = db_config['bucket']

        try:
            self.client = InfluxClient(url=self.url, token=self.token, org=self.org)
            self.write_api = self.client.write_api(write_options=SYNCHRONOUS)
            self.query_api = self.client.query_api()
            logger.info("Connected to InfluxDB")
        except Exception as e:
            logger.error(f"Failed to connect to InfluxDB: {e}")
            self.client = None

    def check_connection(self):
        """Check if database connection is alive"""
        try:
            if self.client:
                self.client.ping()
                return True
            return False
        except:
            return False

    def write_sensor_data(self, measurement, tags, fields):
        """Write sensor data to InfluxDB"""
        try:
            if not self.client:
                logger.error("InfluxDB client not initialized")
                return False

            point = Point(measurement)

            # Add tags
            for key, value in tags.items():
                point = point.tag(key, value)

            # Add fields
            for key, value in fields.items():
                point = point.field(key, value)

            # Add timestamp
            point = point.time(datetime.utcnow(), WritePrecision.NS)

            self.write_api.write(bucket=self.bucket, record=point)
            logger.debug(f"Wrote data to InfluxDB: {measurement}")
            return True

        except Exception as e:
            logger.error(f"Error writing to InfluxDB: {e}")
            return False

    def query_sensor_data(self, measurement, hours=24, device_id=None):
        """Query sensor data from InfluxDB"""
        try:
            if not self.client:
                logger.error("InfluxDB client not initialized")
                return []

            # Build query
            query = f'''
                from(bucket: "{self.bucket}")
                |> range(start: -{hours}h)
                |> filter(fn: (r) => r["_measurement"] == "{measurement}")
            '''

            if device_id:
                query += f'|> filter(fn: (r) => r["device_id"] == "{device_id}")'

            result = self.query_api.query(query)

            # Process results
            data = []
            for table in result:
                for record in table.records:
                    data.append({
                        'time': record.get_time().isoformat(),
                        'field': record.get_field(),
                        'value': record.get_value(),
                        'device_id': record.values.get('device_id')
                    })

            return data

        except Exception as e:
            logger.error(f"Error querying InfluxDB: {e}")
            return []

    def query_latest_data(self, measurement, device_id=None):
        """Get latest sensor readings"""
        try:
            if not self.client:
                return {}

            query = f'''
                from(bucket: "{self.bucket}")
                |> range(start: -1h)
                |> filter(fn: (r) => r["_measurement"] == "{measurement}")
            '''

            if device_id:
                query += f'|> filter(fn: (r) => r["device_id"] == "{device_id}")'

            query += '|> last()'

            result = self.query_api.query(query)

            latest_data = {}
            for table in result:
                for record in table.records:
                    latest_data[record.get_field()] = record.get_value()

            return latest_data

        except Exception as e:
            logger.error(f"Error querying latest data: {e}")
            return {}

    def get_statistics(self, measurement, hours=24, device_id=None):
        """Calculate statistical summary"""
        try:
            if not self.client:
                return {}

            fields = ['temperature', 'humidity', 'soil_moisture', 'light', 'ph', 'ec']
            stats = {}

            for field in fields:
                query = f'''
                    from(bucket: "{self.bucket}")
                    |> range(start: -{hours}h)
                    |> filter(fn: (r) => r["_measurement"] == "{measurement}")
                    |> filter(fn: (r) => r["_field"] == "{field}")
                '''

                if device_id:
                    query += f'|> filter(fn: (r) => r["device_id"] == "{device_id}")'

                # Calculate mean, min, max
                for stat_type in ['mean', 'min', 'max']:
                    stat_query = query + f'|> {stat_type}()'
                    result = self.query_api.query(stat_query)

                    for table in result:
                        for record in table.records:
                            key = f"{field}_{stat_type}"
                            stats[key] = round(record.get_value(), 2)

            return stats

        except Exception as e:
            logger.error(f"Error calculating statistics: {e}")
            return {}

    def close(self):
        """Close InfluxDB connection"""
        if self.client:
            self.client.close()
            logger.info("InfluxDB connection closed")
