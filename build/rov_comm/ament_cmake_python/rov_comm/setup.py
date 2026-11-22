from setuptools import find_packages
from setuptools import setup

setup(
    name='rov_comm',
    version='1.0.0',
    packages=find_packages(
        include=('rov_comm', 'rov_comm.*')),
)
